#include <chrono>
#include <exception>
#include <filesystem>
#include <fstream>
#include <format>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/matricule.hpp"
#include "uincampus/residences/attributeur.hpp"
#include "uincampus/residences/chambre.hpp"
#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/loyer.hpp"
#include "uincampus/residences/montant.hpp"
#include "uincampus/residences/parc.hpp"
#include "uincampus/residences/PersistanceCsv.hpp"
#include "uincampus/residences/politique.hpp"
#include "uincampus/residences/registre_demandes.hpp"
#include "uincampus/residences/residence.hpp"
#include "uincampus/residences/sejour.hpp"
#include "uincampus/residences/suivi.hpp"
#include "uincampus/residences/gestion.hpp"

namespace {

using uin::Matricule;
using uin::residences::Attributeur;
using uin::residences::Batiment;
using uin::residences::Chambre;
using uin::residences::Criteres;
using uin::residences::Demande;
using uin::residences::EtatDemande;
using uin::residences::EnregistrementChambre;
using uin::residences::EnregistrementLoyer;
using uin::residences::Parc;
using uin::residences::PersistanceCsv;
using uin::residences::PolitiqueDistance;
using uin::residences::RegistreDemandes;
using uin::residences::Residence;
using uin::residences::ErreurResidence;
using uin::residences::EtatLieux;
using uin::residences::Loyer;
using uin::residences::Montant;
using uin::residences::Sejour;
using uin::residences::Suivi;
using uin::residences::Donnees;
using uin::residences::Gestion;
using uin::residences::EnregistrementSejour;
using uin::residences::TypeChambre;

/// Un cas de vérification : un nom et une action qui lève une exception si elle échoue.
struct Cas {
    std::string nom;
    std::function<void()> corps;
};

void exiger(bool condition, const std::string& message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
}

/// Vérifie que l'action lève bien une ErreurResidence.
void exigerErreurResidence(const std::function<void()>& action, const std::string& message)
{
    try {
        action();
    } catch (const ErreurResidence&) {
        return;
    }
    throw std::runtime_error(message);
}

/// Parc d'une résidence, d'un bâtiment, avec les chambres données.
Parc parcAvec(std::vector<Chambre> chambres)
{
    Batiment batiment{"A"};
    for (auto& chambre : chambres) {
        batiment.ajouterChambre(std::move(chambre));
    }
    Residence residence{"Residence Nord"};
    residence.ajouterBatiment(std::move(batiment));
    Parc parc;
    parc.ajouterResidence(std::move(residence));
    return parc;
}

/// Demande de logement déposée en octobre 2026, au jour donné.
Demande demandeDe(const std::string& matricule, int distanceKm, unsigned jour)
{
    return Demande{Matricule{matricule}, Criteres{distanceKm, 1, 12.0},
                   std::chrono::year{2026} / std::chrono::October / std::chrono::day{jour}};
}

/// Fichier temporaire supprimé à la fin du cas, même en cas d'échec.
struct FichierTemporaire {
    std::filesystem::path chemin;
    explicit FichierTemporaire(const std::string& nom)
        : chemin{std::filesystem::temp_directory_path() / nom}
    {
    }
    ~FichierTemporaire()
    {
        std::error_code ignore;
        std::filesystem::remove(chemin, ignore);
    }
    FichierTemporaire(const FichierTemporaire&) = delete;
    FichierTemporaire& operator=(const FichierTemporaire&) = delete;
};

int executer(const std::vector<Cas>& cas)
{
    int echecs = 0;
    for (const auto& c : cas) {
        try {
            c.corps();
            std::cout << std::format("[OK]    {}\n", c.nom);
        } catch (const std::exception& e) {
            ++echecs;
            std::cout << std::format("[ECHEC] {} : {}\n", c.nom, e.what());
        }
    }
    std::cout << std::format("\n{} cas, {} échec(s)\n", cas.size(), echecs);
    return echecs;
}

} // namespace

int main()
{
    const std::vector<Cas> cas = {
        {"Montant : un montant négatif est refusé",
         [] {
             bool refuse = false;
             try {
                 [[maybe_unused]] const Montant m{-1};
             } catch (const std::invalid_argument&) {
                 refuse = true;
             }
             exiger(refuse, "montant négatif accepté");
         }},
        {"Loyer : un paiement partiel laisse un reste",
         [] {
             Loyer l{"UIN-2026-001", "2026-12", 10000};
             l.enregistrerPaiement(4000);
             exiger(l.resteAPayerFcfa() == 6000, "reste attendu : 6000");
             exiger(l.aImpaye(), "le loyer devrait être impayé");
         }},
        {"Loyer : le solde exact règle le loyer",
         [] {
             Loyer l{"UIN-2026-001", "2026-12", 10000};
             l.enregistrerPaiement(10000);
             exiger(l.estRegle(), "le loyer devrait être réglé");
         }},
        {"Loyer : un paiement excessif est refusé sans rien modifier",
         [] {
             Loyer l{"UIN-2026-001", "2026-12", 10000};
             l.enregistrerPaiement(4000);
             exigerErreurResidence([&] { l.enregistrerPaiement(7000); }, "paiement excessif accepté");
             exiger(l.montantPayeFcfa() == 4000, "loyer modifié malgré l'erreur");
         }},
        {"Sejour : une sortie enregistre la date et l'état",
         [] {
             Sejour s{"UIN-2026-001", "A101", "2026-10-01", EtatLieux::Bon};
             s.cloturer("2026-12-20", EtatLieux::Moyen);
             exiger(!s.estActif(), "le séjour devrait être clos");
             exiger(s.etatSortie() == EtatLieux::Moyen, "état de sortie attendu : Moyen");
         }},
        {"Sejour : clôturer deux fois est refusé",
         [] {
             Sejour s{"UIN-2026-001", "A101", "2026-10-01", EtatLieux::Bon};
             s.cloturer("2026-12-20", EtatLieux::Bon);
             exigerErreurResidence([&] { s.cloturer("2026-12-21", EtatLieux::Bon); },
                                   "double clôture acceptée");
         }},
        {"Chambre double à moitié occupée : accepte une personne, puis est pleine",
         [] {
             Chambre c{"A102", TypeChambre::Double};
             c.loger(Matricule{"UIN-2026-001"});
             exiger(c.aUnePlace(), "il devrait rester une place");
             c.loger(Matricule{"UIN-2026-002"});
             exiger(!c.aUnePlace(), "la chambre devrait être pleine");
             exigerErreurResidence([&] { c.loger(Matricule{"UIN-2026-003"}); },
                                   "troisième occupant accepté");
         }},
        {"Sortie puis réattribution : la place libérée est réutilisable",
         [] {
             Chambre c{"A101", TypeChambre::Simple};
             c.loger(Matricule{"UIN-2026-001"});
             c.liberer(Matricule{"UIN-2026-001"});
             c.loger(Matricule{"UIN-2026-002"});
             exiger(c.nbOccupants() == 1, "un seul occupant attendu");
         }},
        {"Parc : une double à moitié occupée est préférée à une chambre vide",
         [] {
             Chambre double_{"D1", TypeChambre::Double};
             double_.loger(Matricule{"UIN-2026-001"});
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}, std::move(double_)});
             const Chambre* choisie = parc.chercherPlace();
             exiger(choisie != nullptr && choisie->code() == "D1", "la double D1 était attendue");
         }},
        {"Attributeur : une égalité de score est départagée de façon déterministe",
         [] {
             RegistreDemandes registre;
             registre.ajouter(demandeDe("UIN-2026-002", 100, 5));
             registre.ajouter(demandeDe("UIN-2026-001", 100, 5));
             registre.ajouter(demandeDe("UIN-2026-003", 100, 1));
             const PolitiqueDistance politique;
             const auto classement = politique.classer(registre.enAttente());
             exiger(classement.size() == 3, "trois demandes attendues");
             exiger(classement[0]->matricule() == "UIN-2026-003", "la plus ancienne passe d'abord");
             exiger(classement[1]->matricule() == "UIN-2026-001", "puis le matricule le plus petit");
             exiger(classement[2]->matricule() == "UIN-2026-002", "puis le suivant");
         }},
        {"Attributeur : plus de chambre libre, la demande reste en attente",
         [] {
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}});
             RegistreDemandes registre;
             registre.ajouter(demandeDe("UIN-2026-001", 300, 1));
             registre.ajouter(demandeDe("UIN-2026-002", 100, 2));
             Attributeur attributeur{parc, registre};
             const auto rapport = attributeur.attribuer(PolitiqueDistance{});
             exiger(rapport.attribuees.size() == 1, "une seule attribution attendue");
             exiger(rapport.nonServies.size() == 1, "une demande non servie attendue");
             const Demande* nonServie = registre.trouver(Matricule{"UIN-2026-002"});
             exiger(nonServie != nullptr && nonServie->etat() == EtatDemande::EnAttente,
                    "la demande non servie doit rester en attente");
         }},
        {"Attributeur : sortie puis réattribution de la chambre libérée",
         [] {
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}});
             RegistreDemandes registre;
             registre.ajouter(demandeDe("UIN-2026-001", 300, 1));
             registre.ajouter(demandeDe("UIN-2026-002", 100, 2));
             Attributeur attributeur{parc, registre};
             static_cast<void>(attributeur.attribuer(PolitiqueDistance{}));
             Demande* premiere = registre.trouver(Matricule{"UIN-2026-001"});
             Demande* seconde = registre.trouver(Matricule{"UIN-2026-002"});
             exiger(premiere != nullptr && seconde != nullptr, "demandes introuvables");
             parc.trouverChambre("S1")->liberer(premiere->matricule());
             premiere->remettreEnAttente();
             const auto resultat = attributeur.attribuerDemande(*seconde);
             exiger(resultat.has_value(), "la chambre libérée devait être réattribuée");
             exiger(seconde->chambre().has_value() && *seconde->chambre() == "S1",
                    "la seconde demande devait recevoir S1");
         }},
        {"Fichier : aller-retour des loyers (écrire puis relire)",
         [] {
             const FichierTemporaire fichier{"uin_verif_loyers.csv"};
             const std::vector<EnregistrementLoyer> avant = {
                 {"UIN-2026-001", "2026-12", 10000, 4000},
                 {"UIN-2026-002", "2026-12", 10000, 10000},
             };
             PersistanceCsv::sauvegarderLoyers(fichier.chemin, avant);
             const auto apres = PersistanceCsv::chargerLoyers(fichier.chemin);
             exiger(apres.size() == avant.size(), "nombre de loyers différent après relecture");
             for (std::size_t i = 0; i < avant.size(); ++i) {
                 exiger(apres[i].matricule == avant[i].matricule && apres[i].mois == avant[i].mois &&
                            apres[i].montantDu == avant[i].montantDu &&
                            apres[i].montantPaye == avant[i].montantPaye,
                        "un loyer a changé après relecture");
             }
         }},
        {"Fichier : aller-retour des chambres (écrire puis relire)",
         [] {
             const FichierTemporaire fichier{"uin_verif_chambres.csv"};
             const std::vector<EnregistrementChambre> avant = {
                 {"Residence Nord", "A", "A101", "simple", "libre", {}},
                 {"Residence Nord", "A", "A102", "double", "occupee", {"UIN-2026-001"}},
             };
             PersistanceCsv::sauvegarderChambres(fichier.chemin, avant);
             const auto apres = PersistanceCsv::chargerChambres(fichier.chemin);
             exiger(apres.size() == avant.size(), "nombre de chambres différent après relecture");
             exiger(apres[1].code == "A102" && apres[1].occupants == avant[1].occupants,
                    "les occupants ont changé après relecture");
         }},
        {"Fichier : un fichier corrompu est refusé avec une erreur",
         [] {
             const FichierTemporaire fichier{"uin_verif_corrompu.csv"};
             {
                 std::ofstream sortie{fichier.chemin};
                 sortie << "ceci n'est pas un en-tête valide\n1;2;3\n";
             }
             bool refuse = false;
             try {
                 [[maybe_unused]] const auto loyers = PersistanceCsv::chargerLoyers(fichier.chemin);
             } catch (const std::exception&) {
                 refuse = true;
             }
             exiger(refuse, "fichier corrompu accepté");
         }},
        {"Fichier : un fichier absent est refusé avec une erreur",
         [] {
             bool refuse = false;
             try {
                 [[maybe_unused]] const auto loyers = PersistanceCsv::chargerLoyers(
                     std::filesystem::temp_directory_path() / "uin_verif_inexistant.csv");
             } catch (const std::exception&) {
                 refuse = true;
             }
             exiger(refuse, "fichier absent accepté");
         }},
        {"Sejour : une date invalide ou une sortie avant l'entrée est refusée",
         [] {
             exigerErreurResidence(
                 [] { Sejour{"UIN-2026-001", "A101", "2026-02-30", EtatLieux::Bon}; },
                 "date impossible acceptée");
             Sejour s{"UIN-2026-001", "A101", "2026-10-01", EtatLieux::Bon};
             exigerErreurResidence([&] { s.cloturer("2026-09-01", EtatLieux::Bon); },
                                   "sortie avant l'entrée acceptée");
             exiger(s.estActif(), "séjour modifié malgré l'erreur");
         }},
        {"Suivi : entrée après attribution, puis sortie",
         [] {
             using namespace std::chrono;
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}});
             RegistreDemandes registre;
             registre.ajouter(demandeDe("UIN-2026-001", 300, 1));
             Attributeur attributeur{parc, registre};
             static_cast<void>(attributeur.attribuer(PolitiqueDistance{}));
             Suivi suivi{parc, registre};
             const Matricule m{"UIN-2026-001"};
             suivi.enregistrerEntree(m, "S1", 2026y / October / 5d, EtatLieux::Bon);
             exiger(parc.trouverChambre("S1")->nbOccupants() == 1, "logé deux fois");
             suivi.enregistrerSortie(m, 2026y / December / 20d, EtatLieux::Moyen);
             exiger(parc.trouverChambre("S1")->nbOccupants() == 0, "place non libérée");
         }},
        {"Suivi : une entrée dans une chambre pleine ne modifie rien",
         [] {
             using namespace std::chrono;
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}});
             const RegistreDemandes registre;
             Suivi suivi{parc, registre};
             suivi.enregistrerEntree(Matricule{"UIN-2026-001"}, "S1", 2026y / October / 1d,
                                     EtatLieux::Bon);
             exigerErreurResidence(
                 [&] {
                     suivi.enregistrerEntree(Matricule{"UIN-2026-002"}, "S1",
                                             2026y / October / 2d, EtatLieux::Bon);
                 },
                 "chambre pleine acceptée");
             exiger(suivi.sejours().size() == 1, "séjour ajouté malgré l'erreur");
         }},
        {"Suivi : impayés, total en FCFA et loyer en double refusé",
         [] {
             using namespace std::chrono;
             Parc parc;
             const RegistreDemandes registre;
             Suivi suivi{parc, registre};
             const Matricule m{"UIN-2026-001"};
             suivi.ajouterLoyer(m, 2026y / November, 10000);
             suivi.ajouterLoyer(m, 2026y / December, 10000);
             suivi.enregistrerPaiement(m, 2026y / November, 10000);
             suivi.enregistrerPaiement(m, 2026y / December, 4000);
             exiger(suivi.impayes().size() == 1, "un seul impayé attendu");
             exiger(suivi.totalImpayesFcfa() == 6000, "total attendu : 6000");
             exigerErreurResidence([&] { suivi.ajouterLoyer(m, 2026y / December, 10000); },
                                   "loyer en double accepté");
         }},
        {"Fichier : aller-retour des séjours, puis reprise par Suivi",
         [] {
             const FichierTemporaire fichier{"uin_verif_sejours.csv"};
             const std::vector<EnregistrementSejour> avant = {
                 {"UIN-2026-001", "S1", "2026-10-01", "Bon", "", ""},
             };
             PersistanceCsv::sauvegarderSejours(fichier.chemin, avant);
             const auto apres = PersistanceCsv::chargerSejours(fichier.chemin);
             exiger(apres.size() == 1 && apres[0].matricule == "UIN-2026-001" &&
                        apres[0].dateSortie.empty(),
                    "le séjour a changé après relecture");
             Parc parc = parcAvec({Chambre{"S1", TypeChambre::Simple}});
             const RegistreDemandes registre;
             Suivi suivi{parc, registre};
             suivi.restaurerSejour(Sejour{apres[0].matricule, apres[0].codeChambre,
                                          apres[0].dateEntree, EtatLieux::Bon});
             exiger(parc.trouverChambre("S1")->nbOccupants() == 1, "étudiant non logé");
         }},
        {"Fichier : un matricule invalide est refusé",
         [] {
             const FichierTemporaire fichier{"uin_verif_matricule.csv"};
             {
                 std::ofstream sortie{fichier.chemin};
                 sortie << "matricule;mois;montant_du;montant_paye\nABC;2026-12;10000;0\n";
             }
             exigerErreurResidence(
                 [&] { static_cast<void>(PersistanceCsv::chargerLoyers(fichier.chemin)); },
                 "matricule invalide accepté");
         }},
        {"Gestion : une entrée puis une sortie mettent les données à jour",
         [] {
             using namespace std::chrono;
             Donnees d;
             d.chambres = {{"Residence Nord", "A", "A101", "simple", "libre", {}}};
             const Matricule m{"UIN-2026-001"};
             {
                 Gestion g{d};
                 g.suivi().enregistrerEntree(m, "A101", 2026y / October / 1d, EtatLieux::Bon);
                 g.reporter(d);
             }
             exiger(d.chambres[0].etat == "occupee" && d.sejours.size() == 1, "entrée perdue");
             Gestion g{d};
             g.suivi().enregistrerSortie(m, 2026y / December / 1d, EtatLieux::Moyen);
             g.reporter(d);
             exiger(d.chambres[0].etat == "libre" && d.sejours[0].etatSortie == "Moyen",
                    "sortie perdue");
         }},
        {"Gestion : une demande attribuée à une chambre inconnue est refusée",
         [] {
             Donnees d;
             d.demandes = {{"UIN-2026-001", "2026-10-01", 10, 1, 12.0, "attribuee", "Z9"}};
             exigerErreurResidence([&] { const Gestion g{d}; }, "chambre inconnue acceptée");
         }},
    };
    return executer(cas) == 0 ? 0 : 1;
}
