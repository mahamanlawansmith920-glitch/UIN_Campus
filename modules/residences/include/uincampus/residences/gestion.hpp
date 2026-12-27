#pragma once

#include "uincampus/residences/PersistanceCsv.hpp"
#include "uincampus/residences/parc.hpp"
#include "uincampus/residences/registre_demandes.hpp"
#include "uincampus/residences/suivi.hpp"

#include <chrono>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Rôle : les données du module telles qu'elles sont lues et écrites en CSV.
/// Invariant : aucun, chaque liste peut être vide.
struct Donnees {
    std::vector<EnregistrementChambre> chambres;
    std::vector<EnregistrementDemande> demandes;
    std::vector<EnregistrementLoyer> loyers;
    std::vector<EnregistrementSejour> sejours;
};

/// @throws std::invalid_argument si le texte n'est pas une date AAAA-MM-JJ.
[[nodiscard]] std::chrono::year_month_day versDate(std::string_view texte);

/// @throws std::invalid_argument si le texte n'est pas un mois AAAA-MM.
[[nodiscard]] std::chrono::year_month versMois(std::string_view texte);

/// Rôle : construire les objets du domaine à partir des données, pour y appliquer une opération.
/// Invariant : le parc, le registre et le suivi sont cohérents entre eux.
/// Une opération : construire une Gestion, agir, puis reporter. Si une étape lève une exception,
/// les données d'origine ne changent pas.
class Gestion {
public:
    /// @throws ErreurResidence ou std::invalid_argument si les données sont incohérentes.
    explicit Gestion(const Donnees& donnees);
    Gestion(const Gestion&) = delete;
    Gestion& operator=(const Gestion&) = delete;

    [[nodiscard]] Parc& parc() noexcept { return parc_; }
    [[nodiscard]] RegistreDemandes& registre() noexcept { return registre_; }
    [[nodiscard]] Suivi& suivi() noexcept { return suivi_; }

    /// Recopie l'état du domaine dans les données. Garantie forte.
    void reporter(Donnees& donnees) const;

private:
    Parc parc_;
    RegistreDemandes registre_;
    Suivi suivi_{parc_, registre_};
};

} // namespace uin::residences
