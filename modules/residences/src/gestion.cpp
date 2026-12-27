#include "uincampus/residences/gestion.hpp"

#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/dates.hpp"

#include <algorithm>
#include <charconv>
#include <format>
#include <stdexcept>
#include <string>
#include <utility>

namespace uin::residences {

namespace {

/// Nombre lu dans une partie d'un texte déjà validé.
int partie(std::string_view texte, std::size_t debut, std::size_t longueur)
{
    int valeur{};
    std::from_chars(texte.data() + debut, texte.data() + debut + longueur, valeur);
    return valeur;
}

EtatLieux versEtat(std::string_view texte)
{
    for (const EtatLieux etat : {EtatLieux::Bon, EtatLieux::Moyen, EtatLieux::Degrade}) {
        if (toString(etat) == texte) {
            return etat;
        }
    }
    throw std::invalid_argument("État des lieux inconnu");
}

/// Regroupe les chambres par résidence et bâtiment, dans l'ordre de leur première apparition.
Parc construireParc(const std::vector<EnregistrementChambre>& chambres)
{
    std::vector<std::string> noms;
    for (const auto& c : chambres) {
        if (std::ranges::find(noms, c.residence) == noms.end()) {
            noms.push_back(c.residence);
        }
    }
    Parc parc;
    for (const std::string& nom : noms) {
        std::vector<Batiment> batiments;
        for (const auto& c : chambres) {
            if (c.residence != nom) {
                continue;
            }
            auto batiment = std::ranges::find(batiments, c.batiment, &Batiment::nom);
            if (batiment == batiments.end()) {
                batiments.emplace_back(c.batiment);
                batiment = batiments.end() - 1;
            }
            Chambre chambre{c.code, c.type == "double" ? TypeChambre::Double : TypeChambre::Simple};
            for (const std::string& occupant : c.occupants) {
                chambre.loger(Matricule{occupant});
            }
            if (c.etat == "hors_service") {
                chambre.mettreHorsService();
            }
            batiment->ajouterChambre(std::move(chambre));
        }
        Residence residence{nom};
        for (Batiment& batiment : batiments) {
            residence.ajouterBatiment(std::move(batiment));
        }
        parc.ajouterResidence(std::move(residence));
    }
    return parc;
}

} // namespace

std::chrono::year_month_day versDate(std::string_view texte)
{
    if (!dateValide(texte)) {
        throw std::invalid_argument("Date invalide (AAAA-MM-JJ)");
    }
    return {std::chrono::year{partie(texte, 0, 4)},
            std::chrono::month{static_cast<unsigned>(partie(texte, 5, 2))},
            std::chrono::day{static_cast<unsigned>(partie(texte, 8, 2))}};
}

std::chrono::year_month versMois(std::string_view texte)
{
    if (!moisValide(texte)) {
        throw std::invalid_argument("Mois invalide (AAAA-MM)");
    }
    return {std::chrono::year{partie(texte, 0, 4)},
            std::chrono::month{static_cast<unsigned>(partie(texte, 5, 2))}};
}

Gestion::Gestion(const Donnees& donnees) : parc_{construireParc(donnees.chambres)}
{
    for (const auto& d : donnees.demandes) {
        Demande demande{Matricule{d.matricule},
                        Criteres{d.distanceKm, d.niveauSocial, d.moyenne},
                        versDate(d.dateDemande)};
        if (d.statut == "attribuee") {
            if (parc_.trouverChambre(d.codeChambre) == nullptr) {
                throw ErreurResidence(std::format(
                    "Demande de {} : chambre {} inconnue (chargez d'abord les chambres)",
                    d.matricule, d.codeChambre));
            }
            demande.attribuer(d.codeChambre);
        }
        registre_.ajouter(std::move(demande));
    }
    for (const auto& s : donnees.sejours) {
        Sejour sejour{s.matricule, s.codeChambre, s.dateEntree, versEtat(s.etatEntree)};
        if (!s.dateSortie.empty()) {
            sejour.cloturer(s.dateSortie, versEtat(s.etatSortie));
        }
        suivi_.restaurerSejour(std::move(sejour));
    }
    for (const auto& l : donnees.loyers) {
        Loyer loyer{l.matricule, l.mois, l.montantDu};
        if (l.montantPaye != 0) {
            loyer.enregistrerPaiement(l.montantPaye);
        }
        suivi_.restaurerLoyer(std::move(loyer));
    }
}

void Gestion::reporter(Donnees& donnees) const
{
    Donnees copie = donnees;
    for (auto& c : copie.chambres) {
        const Chambre* chambre = parc_.trouverChambre(c.code);
        c.occupants.clear();
        for (const Matricule& occupant : chambre->occupants()) {
            c.occupants.push_back(occupant.texte());
        }
        if (chambre->etat() == EtatChambre::HorsService) {
            c.etat = "hors_service";
        } else {
            c.etat = c.occupants.empty() ? "libre" : "occupee";
        }
    }
    for (auto& d : copie.demandes) {
        const Demande* demande = registre_.trouver(Matricule{d.matricule});
        const bool attribuee = demande->etat() == EtatDemande::Attribuee;
        d.statut = attribuee ? "attribuee" : "en_attente";
        d.codeChambre = attribuee ? *demande->chambre() : "";
    }
    copie.loyers.clear();
    for (const Loyer& l : suivi_.loyers()) {
        copie.loyers.push_back({l.matricule(), l.mois(), l.montantDuFcfa(), l.montantPayeFcfa()});
    }
    copie.sejours.clear();
    for (const Sejour& s : suivi_.sejours()) {
        copie.sejours.push_back(
            {s.matricule(), s.codeChambre(), s.dateEntree(), std::string{toString(s.etatEntree())},
             s.dateSortie(), s.estActif() ? "" : std::string{toString(s.etatSortie())}});
    }
    donnees = std::move(copie);
}

} // namespace uin::residences
