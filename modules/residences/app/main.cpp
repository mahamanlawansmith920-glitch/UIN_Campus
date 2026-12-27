#include "uincampus/erreurs.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/PersistanceCsv.hpp"
#include "uincampus/residences/Rapports.hpp"
#include "uincampus/residences/attributeur.hpp"
#include "uincampus/residences/dates.hpp"
#include "uincampus/residences/gestion.hpp"

#include <charconv>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <optional>
#include <print>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace uin::residences;

enum class CodeRetour : int { Ok = 0, ErreurFichier = 1, FinEntree = 2 };

enum class Suite { Continuer, Quitter, FinEntree };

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
    std::println("9. Charger les séjours (CSV)");
    std::println("10. Exporter les séjours (CSV pour tableur)");
    std::println("11. Ajouter une chambre");
    std::println("12. Enregistrer une demande");
    std::println("13. Attribuer les chambres");
    std::println("14. Enregistrer une entrée");
    std::println("15. Enregistrer une sortie");
    std::println("16. Ajouter un loyer");
    std::println("17. Enregistrer un paiement");
    std::println("0. Quitter");
    std::println("(Pensez à exporter avant de quitter : 6, 7, 8 et 10.)");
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

/// Redemande tant que la saisie est refusée ; rien en cas de fin d'entrée.
template <typename Valide>
std::optional<std::string> demander(const std::string& invite, const std::string& explication,
                                    Valide valide)
{
    while (true) {
        std::optional<std::string> texte{lireLigne(invite)};
        if (!texte || valide(*texte)) {
            return texte;
        }
        std::println("Saisie invalide : {}", explication);
    }
}

template <typename Nombre> bool lireValeur(std::string_view texte, Nombre& valeur)
{
    const auto [fin, code] = std::from_chars(texte.data(), texte.data() + texte.size(), valeur);
    return code == std::errc{} && fin == texte.data() + texte.size();
}

std::optional<std::string> demanderTexte(const std::string& invite)
{
    return demander(invite, "ce champ est obligatoire.",
                    [](const std::string& s) { return !s.empty(); });
}

std::optional<std::string> demanderMatricule()
{
    return demander("Matricule (UIN-AAAA-NNN) : ", "exemple : UIN-2026-001.",
                    [](const std::string& s) { return uin::Matricule::estValide(s); });
}

std::optional<std::string> demanderDate()
{
    return demander("Date (AAAA-MM-JJ) : ", "exemple : 2026-10-01.",
                    [](const std::string& s) { return dateValide(s); });
}

std::optional<std::string> demanderMois()
{
    return demander("Mois (AAAA-MM) : ", "exemple : 2026-12.",
                    [](const std::string& s) { return moisValide(s); });
}

std::optional<std::string> demanderEtat()
{
    return demander("État des lieux (Bon, Moyen, Degrade) : ", "recopiez l'un des trois mots.",
                    [](const std::string& s) {
                        return s == "Bon" || s == "Moyen" || s == "Degrade";
                    });
}

std::optional<std::string> demanderEntier(const std::string& invite, int min, int max)
{
    return demander(invite, std::format("un entier entre {} et {}.", min, max),
                    [min, max](const std::string& s) {
                        int v{};
                        return lireValeur(s, v) && v >= min && v <= max;
                    });
}

std::optional<std::string> demanderMontant()
{
    return demander("Montant en FCFA : ", "un entier strictement positif.",
                    [](const std::string& s) {
                        std::int64_t v{};
                        return lireValeur(s, v) && v > 0;
                    });
}

std::int64_t enMontant(const std::string& texte)
{
    std::int64_t valeur{};
    lireValeur(texte, valeur);
    return valeur;
}

EtatLieux enEtat(const std::string& texte)
{
    if (texte == "Bon") {
        return EtatLieux::Bon;
    }
    return texte == "Moyen" ? EtatLieux::Moyen : EtatLieux::Degrade;
}

/// Applique une opération : les données ne changent que si elle réussit en entier.
template <typename Operation> void appliquer(Donnees& donnees, Operation operation)
{
    try {
        Gestion gestion{donnees};
        operation(gestion);
        gestion.reporter(donnees);
        std::println("Opération enregistrée.");
    } catch (const uin::ErreurUIN& erreur) {
        std::println("Opération refusée : {}", erreur.what());
    } catch (const std::invalid_argument& erreur) {
        std::println("Opération refusée : {}", erreur.what());
    }
}

/// Ajoute un enregistrement puis vérifie que l'ensemble reste cohérent.
void ajouter(Donnees& donnees, Donnees&& proposition)
{
    try {
        const Gestion verification{proposition};
        donnees = std::move(proposition);
        std::println("Ajout enregistré.");
    } catch (const uin::ErreurUIN& erreur) {
        std::println("Ajout refusé : {}", erreur.what());
    } catch (const std::invalid_argument& erreur) {
        std::println("Ajout refusé : {}", erreur.what());
    }
}

Suite ajouterChambre(Donnees& donnees)
{
    const auto residence = demanderTexte("Résidence : ");
    if (!residence) {
        return Suite::FinEntree;
    }
    const auto batiment = demanderTexte("Bâtiment : ");
    if (!batiment) {
        return Suite::FinEntree;
    }
    const auto code = demanderTexte("Code de la chambre : ");
    if (!code) {
        return Suite::FinEntree;
    }
    const auto type = demander("Type (simple ou double) : ", "simple ou double.",
                               [](const std::string& s) { return s == "simple" || s == "double"; });
    if (!type) {
        return Suite::FinEntree;
    }
    Donnees proposition = donnees;
    proposition.chambres.push_back({*residence, *batiment, *code, *type, "libre", {}});
    ajouter(donnees, std::move(proposition));
    return Suite::Continuer;
}

Suite ajouterDemande(Donnees& donnees)
{
    const auto matricule = demanderMatricule();
    if (!matricule) {
        return Suite::FinEntree;
    }
    const auto date = demanderDate();
    if (!date) {
        return Suite::FinEntree;
    }
    const auto distance = demanderEntier("Distance du domicile (km) : ", 0, 5000);
    if (!distance) {
        return Suite::FinEntree;
    }
    const auto niveau = demanderEntier("Niveau social (0 à 3) : ", 0, 3);
    if (!niveau) {
        return Suite::FinEntree;
    }
    const auto moyenne = demander("Moyenne (0 à 20, avec un point) : ", "exemple : 12.5.",
                                  [](const std::string& s) {
                                      double v{};
                                      return lireValeur(s, v) && v >= 0.0 && v <= 20.0;
                                  });
    if (!moyenne) {
        return Suite::FinEntree;
    }
    int km{};
    int social{};
    double note{};
    lireValeur(*distance, km);
    lireValeur(*niveau, social);
    lireValeur(*moyenne, note);
    Donnees proposition = donnees;
    proposition.demandes.push_back({*matricule, *date, km, social, note, "en_attente", ""});
    ajouter(donnees, std::move(proposition));
    return Suite::Continuer;
}

Suite attribuer(Donnees& donnees)
{
    const auto choix = demanderEntier("Politique (1 distance, 2 sociale, 3 mixte) : ", 1, 3);
    if (!choix) {
        return Suite::FinEntree;
    }
    appliquer(donnees, [&choix](Gestion& gestion) {
        Attributeur attributeur{gestion.parc(), gestion.registre()};
        const PolitiqueDistance distance;
        const PolitiqueSociale sociale;
        const PolitiqueMixte mixte{1.0, 1.0, 1.0};
        const PolitiqueAttribution* politique = &mixte;
        if (*choix == "1") {
            politique = &distance;
        } else if (*choix == "2") {
            politique = &sociale;
        }
        const RapportAttribution rapport = attributeur.attribuer(*politique);
        for (const auto& matricule : rapport.attribuees) {
            const Demande* demande = gestion.registre().trouver(matricule);
            std::println("{} : chambre {}", matricule, *demande->chambre());
        }
        for (const auto& matricule : rapport.nonServies) {
            std::println("{} : aucune chambre disponible", matricule);
        }
    });
    return Suite::Continuer;
}

Suite entree(Donnees& donnees)
{
    const auto matricule = demanderMatricule();
    if (!matricule) {
        return Suite::FinEntree;
    }
    const auto code = demanderTexte("Code de la chambre : ");
    if (!code) {
        return Suite::FinEntree;
    }
    const auto date = demanderDate();
    if (!date) {
        return Suite::FinEntree;
    }
    const auto etat = demanderEtat();
    if (!etat) {
        return Suite::FinEntree;
    }
    appliquer(donnees, [&](Gestion& gestion) {
        gestion.suivi().enregistrerEntree(uin::Matricule{*matricule}, *code, versDate(*date),
                                          enEtat(*etat));
    });
    return Suite::Continuer;
}

Suite sortie(Donnees& donnees)
{
    const auto matricule = demanderMatricule();
    if (!matricule) {
        return Suite::FinEntree;
    }
    const auto date = demanderDate();
    if (!date) {
        return Suite::FinEntree;
    }
    const auto etat = demanderEtat();
    if (!etat) {
        return Suite::FinEntree;
    }
    appliquer(donnees, [&](Gestion& gestion) {
        gestion.suivi().enregistrerSortie(uin::Matricule{*matricule}, versDate(*date),
                                          enEtat(*etat));
    });
    return Suite::Continuer;
}

/// Ajout d'un loyer ou paiement : les deux demandent les mêmes informations.
Suite loyer(Donnees& donnees, bool paiement)
{
    const auto matricule = demanderMatricule();
    if (!matricule) {
        return Suite::FinEntree;
    }
    const auto mois = demanderMois();
    if (!mois) {
        return Suite::FinEntree;
    }
    const auto montant = demanderMontant();
    if (!montant) {
        return Suite::FinEntree;
    }
    appliquer(donnees, [&](Gestion& gestion) {
        const uin::Matricule m{*matricule};
        if (paiement) {
            gestion.suivi().enregistrerPaiement(m, versMois(*mois), enMontant(*montant));
        } else {
            gestion.suivi().ajouterLoyer(m, versMois(*mois), enMontant(*montant));
        }
    });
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
    if (choix == "9") {
        return avecChemin("Chemin sejours.csv : ", [&donnees](const std::filesystem::path& chemin) {
            donnees.sejours = PersistanceCsv::chargerSejours(chemin);
            std::println("OK : {} séjour(s) chargé(s).", donnees.sejours.size());
        });
    }
    if (choix == "10") {
        return avecChemin("Chemin du fichier d'export des séjours : ",
                          [&donnees](const std::filesystem::path& chemin) {
                              PersistanceCsv::sauvegarderSejours(chemin, donnees.sejours);
                              std::println("Export des séjours terminé.");
                          });
    }
    if (choix == "11") {
        return ajouterChambre(donnees);
    }
    if (choix == "12") {
        return ajouterDemande(donnees);
    }
    if (choix == "13") {
        return attribuer(donnees);
    }
    if (choix == "14") {
        return entree(donnees);
    }
    if (choix == "15") {
        return sortie(donnees);
    }
    if (choix == "16") {
        return loyer(donnees, false);
    }
    if (choix == "17") {
        return loyer(donnees, true);
    }
    std::println("Choix invalide : entrez un nombre entre 0 et 17.");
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
