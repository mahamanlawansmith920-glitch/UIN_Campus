#include "uincampus/residences/PersistanceCsv.hpp"

#include "uincampus/matricule.hpp"
#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/Csv.hpp"
#include "uincampus/residences/dates.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <chrono>
#include <cmath>
#include <format>
#include <map>
#include <set>
#include <string_view>
#include <type_traits>

namespace uin::residences {

namespace {

constexpr char separateurOccupants{'|'};

const std::vector<std::string> enteteChambres{"residence", "batiment", "code",
                                              "type",      "etat",     "occupants"};
const std::vector<std::string> enteteDemandes{"matricule",     "date_demande", "distance_km",
                                              "niveau_social", "moyenne",      "statut",
                                              "code_chambre"};
const std::vector<std::string> enteteLoyers{"matricule", "mois", "montant_du", "montant_paye"};
const std::vector<std::string> enteteSejours{"matricule",  "code_chambre", "date_entree",
                                             "etat_entree", "date_sortie", "etat_sortie"};

[[noreturn]] void refuser(const std::filesystem::path& chemin, const LigneCsv& ligne,
                          const std::string& cause)
{
    throw ErreurResidence{std::format("{} : ligne {} : {}", chemin.string(), ligne.numero, cause)};
}

template <typename Nombre>
[[nodiscard]] Nombre lireNombre(const std::string& texte, const LigneCsv& ligne,
                                const std::filesystem::path& chemin, std::string_view nomChamp)
{
    std::string normalise{texte};
    if constexpr (std::is_floating_point_v<Nombre>) {
        std::ranges::replace(normalise, ',', '.');
    }
    Nombre valeur{};
    const char* fin{normalise.data() + normalise.size()};
    const auto [position, code] = std::from_chars(normalise.data(), fin, valeur);
    bool valide{code == std::errc{} && position == fin};
    if constexpr (std::is_floating_point_v<Nombre>) {
        valide = valide && std::isfinite(valeur);
    }
    if (!valide) {
        refuser(chemin, ligne, std::format("{} invalide ('{}')", nomChamp, texte));
    }
    return valeur;
}

void verifierMatricule(const std::string& matricule, const LigneCsv& ligne,
                       const std::filesystem::path& chemin)
{
    if (!Matricule::estValide(matricule)) {
        refuser(chemin, ligne, std::format("matricule '{}' invalide", matricule));
    }
}

void verifierUnique(std::map<std::string, std::size_t>& vus, const std::string& cle,
                    const LigneCsv& ligne, const std::filesystem::path& chemin,
                    std::string_view nom)
{
    const auto [position, ajoute] = vus.emplace(cle, ligne.numero);
    if (!ajoute) {
        refuser(chemin, ligne,
                std::format("doublon : {} '{}' déjà présent à la ligne {}", nom, cle,
                            position->second));
    }
}

[[nodiscard]] std::vector<std::string> separerOccupants(const std::string& texte)
{
    std::vector<std::string> occupants;
    if (texte.empty()) {
        return occupants;
    }
    std::string courant;
    for (const char c : texte) {
        if (c == separateurOccupants) {
            occupants.push_back(courant);
            courant.clear();
        } else {
            courant += c;
        }
    }
    occupants.push_back(courant);
    return occupants;
}

[[nodiscard]] std::string assemblerOccupants(const std::vector<std::string>& occupants)
{
    std::string texte;
    for (const std::string& occupant : occupants) {
        if (!texte.empty()) {
            texte += separateurOccupants;
        }
        texte += occupant;
    }
    return texte;
}

[[nodiscard]] EnregistrementChambre convertirChambre(const LigneCsv& ligne,
                                                     const std::filesystem::path& chemin)
{
    EnregistrementChambre chambre{ligne.champs[0], ligne.champs[1],
                                  ligne.champs[2], ligne.champs[3],
                                  ligne.champs[4], separerOccupants(ligne.champs[5])};

    if (chambre.residence.empty() || chambre.batiment.empty()) {
        refuser(chemin, ligne, "résidence ou bâtiment vide");
    }
    if (chambre.code.empty()) {
        refuser(chemin, ligne, "code de chambre vide");
    }

    std::size_t capacite{0};
    if (chambre.type == "simple") {
        capacite = 1;
    } else if (chambre.type == "double") {
        capacite = 2;
    } else {
        refuser(chemin, ligne,
                std::format("type '{}' invalide (simple ou double attendu)", chambre.type));
    }

    if (chambre.etat != "libre" && chambre.etat != "occupee" && chambre.etat != "hors_service") {
        refuser(chemin, ligne,
                std::format("état '{}' invalide (libre, occupee ou hors_service attendu)",
                            chambre.etat));
    }

    std::set<std::string> vus;
    for (const std::string& occupant : chambre.occupants) {
        verifierMatricule(occupant, ligne, chemin);
        if (!vus.insert(occupant).second) {
            refuser(chemin, ligne, std::format("occupant '{}' en double", occupant));
        }
    }
    if (chambre.occupants.size() > capacite) {
        refuser(chemin, ligne,
                std::format("{} occupant(s) pour une capacité de {}", chambre.occupants.size(),
                            capacite));
    }
    if (chambre.etat == "occupee" && chambre.occupants.empty()) {
        refuser(chemin, ligne, "chambre occupée sans occupant");
    }
    if (chambre.etat != "occupee" && !chambre.occupants.empty()) {
        refuser(chemin, ligne, std::format("chambre '{}' avec des occupants", chambre.etat));
    }
    return chambre;
}

[[nodiscard]] EnregistrementDemande convertirDemande(const LigneCsv& ligne,
                                                     const std::filesystem::path& chemin)
{
    EnregistrementDemande demande{ligne.champs[0],
                                  ligne.champs[1],
                                  lireNombre<int>(ligne.champs[2], ligne, chemin, "distance_km"),
                                  lireNombre<int>(ligne.champs[3], ligne, chemin, "niveau_social"),
                                  lireNombre<double>(ligne.champs[4], ligne, chemin, "moyenne"),
                                  ligne.champs[5],
                                  ligne.champs[6]};

    verifierMatricule(demande.matricule, ligne, chemin);
    if (!dateValide(demande.dateDemande)) {
        refuser(
            chemin, ligne,
            std::format("date_demande '{}' invalide (AAAA-MM-JJ attendu)", demande.dateDemande));
    }
    if (demande.distanceKm < 0) {
        refuser(chemin, ligne, "distance_km négative");
    }
    if (demande.niveauSocial < 0 || demande.niveauSocial > 3) {
        refuser(chemin, ligne, "niveau_social hors de [0, 3]");
    }
    if (demande.moyenne < 0.0 || demande.moyenne > 20.0) {
        refuser(chemin, ligne, "moyenne hors de [0, 20]");
    }
    if (demande.statut != "en_attente" && demande.statut != "attribuee") {
        refuser(
            chemin, ligne,
            std::format("statut '{}' invalide (en_attente ou attribuee attendu)", demande.statut));
    }
    if (demande.statut == "attribuee" && demande.codeChambre.empty()) {
        refuser(chemin, ligne, "demande attribuée sans code de chambre");
    }
    return demande;
}

[[nodiscard]] EnregistrementLoyer convertirLoyer(const LigneCsv& ligne,
                                                 const std::filesystem::path& chemin)
{
    const EnregistrementLoyer loyer{
        ligne.champs[0], ligne.champs[1],
        lireNombre<std::int64_t>(ligne.champs[2], ligne, chemin, "montant_du"),
        lireNombre<std::int64_t>(ligne.champs[3], ligne, chemin, "montant_paye")};

    verifierMatricule(loyer.matricule, ligne, chemin);
    if (!moisValide(loyer.mois)) {
        refuser(chemin, ligne, std::format("mois '{}' invalide (AAAA-MM attendu)", loyer.mois));
    }
    if (loyer.montantDu < 0 || loyer.montantPaye < 0 || loyer.montantPaye > loyer.montantDu) {
        refuser(chemin, ligne,
                std::format("montants incohérents (dû={}, payé={})", loyer.montantDu,
                            loyer.montantPaye));
    }
    return loyer;
}

[[nodiscard]] bool etatLieuxValide(std::string_view etat)
{
    return etat == "Bon" || etat == "Moyen" || etat == "Degrade";
}

[[nodiscard]] EnregistrementSejour convertirSejour(const LigneCsv& ligne,
                                                   const std::filesystem::path& chemin)
{
    const EnregistrementSejour sejour{ligne.champs[0], ligne.champs[1], ligne.champs[2],
                                      ligne.champs[3], ligne.champs[4], ligne.champs[5]};

    verifierMatricule(sejour.matricule, ligne, chemin);
    if (sejour.codeChambre.empty()) {
        refuser(chemin, ligne, "code de chambre vide");
    }
    if (!dateValide(sejour.dateEntree)) {
        refuser(chemin, ligne,
                std::format("date_entree '{}' invalide (AAAA-MM-JJ attendu)", sejour.dateEntree));
    }
    if (!etatLieuxValide(sejour.etatEntree)) {
        refuser(chemin, ligne, std::format("etat_entree '{}' invalide", sejour.etatEntree));
    }
    if (sejour.dateSortie.empty() != sejour.etatSortie.empty()) {
        refuser(chemin, ligne, "date_sortie et etat_sortie doivent être remplis ensemble");
    }
    if (!sejour.dateSortie.empty()) {
        if (!dateValide(sejour.dateSortie) || sejour.dateSortie < sejour.dateEntree) {
            refuser(chemin, ligne, std::format("date_sortie '{}' invalide", sejour.dateSortie));
        }
        if (!etatLieuxValide(sejour.etatSortie)) {
            refuser(chemin, ligne, std::format("etat_sortie '{}' invalide", sejour.etatSortie));
        }
    }
    return sejour;
}

} // namespace

std::vector<EnregistrementSejour> PersistanceCsv::chargerSejours(const std::filesystem::path& chemin)
{
    std::vector<EnregistrementSejour> sejours;
    std::map<std::string, std::size_t> actifsVus;
    for (const LigneCsv& ligne : lireCsv(chemin, enteteSejours)) {
        sejours.push_back(convertirSejour(ligne, chemin));
        if (sejours.back().dateSortie.empty()) {
            verifierUnique(actifsVus, sejours.back().matricule, ligne, chemin, "séjour en cours");
        }
    }
    return sejours;
}

void PersistanceCsv::sauvegarderSejours(const std::filesystem::path& chemin,
                                        const std::vector<EnregistrementSejour>& sejours)
{
    std::vector<std::vector<std::string>> lignes;
    for (const EnregistrementSejour& s : sejours) {
        lignes.push_back({s.matricule, s.codeChambre, s.dateEntree, s.etatEntree, s.dateSortie,
                          s.etatSortie});
    }
    ecrireCsv(chemin, enteteSejours, lignes);
}

std::vector<EnregistrementChambre>
PersistanceCsv::chargerChambres(const std::filesystem::path& chemin)
{
    std::vector<EnregistrementChambre> chambres;
    std::map<std::string, std::size_t> codesVus;
    for (const LigneCsv& ligne : lireCsv(chemin, enteteChambres)) {
        chambres.push_back(convertirChambre(ligne, chemin));
        verifierUnique(codesVus, chambres.back().code, ligne, chemin, "code de chambre");
    }
    return chambres;
}

std::vector<EnregistrementDemande>
PersistanceCsv::chargerDemandes(const std::filesystem::path& chemin)
{
    std::vector<EnregistrementDemande> demandes;
    std::map<std::string, std::size_t> matriculesVus;
    for (const LigneCsv& ligne : lireCsv(chemin, enteteDemandes)) {
        demandes.push_back(convertirDemande(ligne, chemin));
        verifierUnique(matriculesVus, demandes.back().matricule, ligne, chemin, "matricule");
    }
    return demandes;
}

std::vector<EnregistrementLoyer> PersistanceCsv::chargerLoyers(const std::filesystem::path& chemin)
{
    std::vector<EnregistrementLoyer> loyers;
    std::map<std::string, std::size_t> loyersVus;
    for (const LigneCsv& ligne : lireCsv(chemin, enteteLoyers)) {
        loyers.push_back(convertirLoyer(ligne, chemin));
        verifierUnique(loyersVus, loyers.back().matricule + " " + loyers.back().mois, ligne, chemin,
                       "loyer (matricule et mois)");
    }
    return loyers;
}

void PersistanceCsv::sauvegarderChambres(const std::filesystem::path& chemin,
                                         const std::vector<EnregistrementChambre>& chambres)
{
    std::vector<std::vector<std::string>> lignes;
    for (const EnregistrementChambre& c : chambres) {
        lignes.push_back(
            {c.residence, c.batiment, c.code, c.type, c.etat, assemblerOccupants(c.occupants)});
    }
    ecrireCsv(chemin, enteteChambres, lignes);
}

void PersistanceCsv::sauvegarderDemandes(const std::filesystem::path& chemin,
                                         const std::vector<EnregistrementDemande>& demandes)
{
    std::vector<std::vector<std::string>> lignes;
    for (const EnregistrementDemande& d : demandes) {
        lignes.push_back({d.matricule, d.dateDemande, std::to_string(d.distanceKm),
                          std::to_string(d.niveauSocial), std::format("{:.2f}", d.moyenne),
                          d.statut, d.codeChambre});
    }
    ecrireCsv(chemin, enteteDemandes, lignes);
}

void PersistanceCsv::sauvegarderLoyers(const std::filesystem::path& chemin,
                                       const std::vector<EnregistrementLoyer>& loyers)
{
    std::vector<std::vector<std::string>> lignes;
    for (const EnregistrementLoyer& l : loyers) {
        lignes.push_back(
            {l.matricule, l.mois, std::to_string(l.montantDu), std::to_string(l.montantPaye)});
    }
    ecrireCsv(chemin, enteteLoyers, lignes);
}

} // namespace uin::residences
