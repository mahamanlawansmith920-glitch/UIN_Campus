#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace uin::residences {

/// Rôle : une chambre lue dans chambres.csv.
/// Invariant : le type est « simple » ou « double » ; l'état est « libre », « occupee » ou
/// « hors_service » ; il y a au plus 1 occupant (simple) ou 2 (double) ; une chambre occupée a
/// au moins un occupant, et les autres n'en ont aucun.
struct EnregistrementChambre {
    std::string residence;
    std::string batiment;
    std::string code;
    std::string type;
    std::string etat;
    std::vector<std::string> occupants;
};

/// Rôle : une demande de logement lue dans demandes.csv.
/// Invariant : le matricule et la date sont valides ; la distance n'est pas négative ; le niveau
/// social est entre 0 et 3 ; la moyenne est entre 0 et 20 ; une demande attribuée a une chambre.
struct EnregistrementDemande {
    std::string matricule;
    std::string dateDemande;
    int distanceKm{};
    int niveauSocial{};
    double moyenne{};
    std::string statut;
    std::string codeChambre;
};

/// Rôle : un loyer mensuel lu dans loyers.csv, en francs CFA entiers.
/// Invariant : le matricule et le mois sont valides ; le montant payé n'est jamais négatif et
/// ne dépasse pas le montant dû.
struct EnregistrementLoyer {
    std::string matricule;
    std::string mois;
    std::int64_t montantDu{};
    std::int64_t montantPaye{};
};

/// Rôle : un séjour lu dans sejours.csv.
/// Invariant : matricule et dates valides ; les états valent « Bon », « Moyen » ou « Degrade » ;
/// date et état de sortie sont vides tous les deux (séjour en cours) ou remplis tous les deux.
struct EnregistrementSejour {
    std::string matricule;
    std::string codeChambre;
    std::string dateEntree;
    std::string etatEntree;
    std::string dateSortie;
    std::string etatSortie;
};

/// Rôle : charger et sauvegarder les fichiers CSV du module.
/// Invariant : la classe n'a pas d'état. Un chargement marche en tout ou rien : au premier
/// problème, il lance une exception qui donne le fichier, la ligne et la cause.
class PersistanceCsv {
  public:
    [[nodiscard]] static std::vector<EnregistrementChambre>
    chargerChambres(const std::filesystem::path& chemin);
    [[nodiscard]] static std::vector<EnregistrementDemande>
    chargerDemandes(const std::filesystem::path& chemin);
    [[nodiscard]] static std::vector<EnregistrementLoyer>
    chargerLoyers(const std::filesystem::path& chemin);

    [[nodiscard]] static std::vector<EnregistrementSejour>
    chargerSejours(const std::filesystem::path& chemin);
    static void sauvegarderSejours(const std::filesystem::path& chemin,
                                   const std::vector<EnregistrementSejour>& sejours);

    static void sauvegarderChambres(const std::filesystem::path& chemin,
                                    const std::vector<EnregistrementChambre>& chambres);
    static void sauvegarderDemandes(const std::filesystem::path& chemin,
                                    const std::vector<EnregistrementDemande>& demandes);
    static void sauvegarderLoyers(const std::filesystem::path& chemin,
                                  const std::vector<EnregistrementLoyer>& loyers);
};

} // namespace uin::residences