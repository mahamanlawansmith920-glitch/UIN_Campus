#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/PersistanceCsv.hpp"
#include "uincampus/residences/Rapports.hpp"

#include <filesystem>
#include <iostream>
#include <optional>
#include <print>
#include <string>
#include <vector>

namespace {

using namespace uin::residences;

enum class CodeRetour : int { Ok = 0, ErreurFichier = 1, FinEntree = 2 };

enum class Suite { Continuer, Quitter, FinEntree };

/// Rôle : garder en mémoire les données chargées par le menu.
/// Invariant : aucun, chaque liste peut être vide.
struct Donnees {
    std::vector<EnregistrementChambre> chambres;
    std::vector<EnregistrementDemande> demandes;
    std::vector<EnregistrementLoyer> loyers;
};

std::optional<std::string> lireLigne(const std::string& invite)
{
    std::print("{}", invite);
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        std::println(stderr, "\nFin de l'entrée détectée (Ctrl+D) : arrêt du programme.");
        return std::nullopt;
    }
    return ligne;
}

void afficherMenu()
{
    std::println("\n=== UIN-Campus : Résidences universitaires ===");
    std::println("1. Charger les chambres (CSV)");
    std::println("2. Charger les demandes (CSV)");
    std::println("3. Charger les loyers (CSV)");
    std::println("4. Afficher le rapport d'occupation");
    std::println("5. Afficher le rapport des impayés");
    std::println("6. Exporter les chambres (CSV pour tableur)");
    std::println("7. Exporter les demandes (CSV pour tableur)");
    std::println("8. Exporter les loyers (CSV pour tableur)");
    std::println("0. Quitter");
}

template <typename Action> Suite avecChemin(const std::string& invite, Action action)
{
    const std::optional<std::string> chemin{lireLigne(invite)};
    if (!chemin) {
        return Suite::FinEntree;
    }
    action(std::filesystem::path{*chemin});
    return Suite::Continuer;
}

Suite traiter(const std::string& choix, Donnees& donnees)
{
    if (choix == "0") {
        return Suite::Quitter;
    }
    if (choix == "1") {
        return avecChemin(
            "Chemin chambres.csv : ", [&donnees](const std::filesystem::path& chemin) {
                donnees.chambres = PersistanceCsv::chargerChambres(chemin);
                std::println("OK : {} chambre(s) chargée(s).", donnees.chambres.size());
            });
    }
    if (choix == "2") {
        return avecChemin(
            "Chemin demandes.csv : ", [&donnees](const std::filesystem::path& chemin) {
                donnees.demandes = PersistanceCsv::chargerDemandes(chemin);
                std::println("OK : {} demande(s) chargée(s).", donnees.demandes.size());
            });
    }
    if (choix == "3") {
        return avecChemin("Chemin loyers.csv : ", [&donnees](const std::filesystem::path& chemin) {
            donnees.loyers = PersistanceCsv::chargerLoyers(chemin);
            std::println("OK : {} loyer(s) chargé(s).", donnees.loyers.size());
        });
    }
    if (choix == "4") {
        afficherRapportOccupation(donnees.chambres);
        return Suite::Continuer;
    }
    if (choix == "5") {
        afficherRapportImpayes(donnees.loyers);
        return Suite::Continuer;
    }
    if (choix == "6") {
        return avecChemin("Chemin du fichier d'export des chambres : ",
                          [&donnees](const std::filesystem::path& chemin) {
                              PersistanceCsv::sauvegarderChambres(chemin, donnees.chambres);
                              std::println("Export des chambres terminé.");
                          });
    }
    if (choix == "7") {
        return avecChemin("Chemin du fichier d'export des demandes : ",
                          [&donnees](const std::filesystem::path& chemin) {
                              PersistanceCsv::sauvegarderDemandes(chemin, donnees.demandes);
                              std::println("Export des demandes terminé.");
                          });
    }
    if (choix == "8") {
        return avecChemin("Chemin du fichier d'export des loyers : ",
                          [&donnees](const std::filesystem::path& chemin) {
                              PersistanceCsv::sauvegarderLoyers(chemin, donnees.loyers);
                              std::println("Export des loyers terminé.");
                          });
    }
    std::println("Choix invalide : entrez un chiffre entre 0 et 8.");
    return Suite::Continuer;
}

} // namespace

int main()
{
    Donnees donnees;

    while (true) {
        afficherMenu();
        const std::optional<std::string> choix{lireLigne("Votre choix : ")};
        if (!choix) {
            return static_cast<int>(CodeRetour::FinEntree);
        }

        try {
            switch (traiter(*choix, donnees)) {
            case Suite::Quitter:
                return static_cast<int>(CodeRetour::Ok);
            case Suite::FinEntree:
                return static_cast<int>(CodeRetour::FinEntree);
            case Suite::Continuer:
                break;
            }
        } catch (const uin::ErreurUIN& erreur) {
            std::println(stderr, "Erreur : {}", erreur.what());
            return static_cast<int>(CodeRetour::ErreurFichier);
        }
    }
}