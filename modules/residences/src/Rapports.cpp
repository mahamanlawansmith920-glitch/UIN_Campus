#include "uincampus/residences/Rapports.hpp"

#include <cstddef>
#include <cstdint>
#include <print>

namespace uin::residences {

void afficherRapportOccupation(const std::vector<EnregistrementChambre>& chambres)
{
    std::size_t libres{0};
    std::size_t occupees{0};
    std::size_t horsService{0};

    for (const EnregistrementChambre& chambre : chambres) {
        if (chambre.etat == "libre") {
            ++libres;
        } else if (chambre.etat == "occupee") {
            ++occupees;
        } else {
            ++horsService;
        }
    }

    std::println("\n--- Rapport d'occupation ---");
    std::println("Total chambres : {}", chambres.size());
    std::println("Libres         : {}", libres);
    std::println("Occupées       : {}", occupees);
    std::println("Hors service   : {}", horsService);
}

void afficherRapportImpayes(const std::vector<EnregistrementLoyer>& loyers)
{
    std::int64_t totalImpayes{0};

    std::println("\n--- Rapport des impayés (FCFA) ---");
    for (const EnregistrementLoyer& loyer : loyers) {
        const std::int64_t reste{loyer.montantDu - loyer.montantPaye};
        if (reste > 0) {
            std::println("- {} ({}) : reste {} FCFA", loyer.matricule, loyer.mois, reste);
            totalImpayes += reste;
        }
    }
    std::println("Total impayés : {} FCFA", totalImpayes);
}

} // namespace uin::residences