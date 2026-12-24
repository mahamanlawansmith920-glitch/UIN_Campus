#pragma once

#include "uincampus/residences/chambre.hpp"

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Bâtiment d'une résidence : regroupe des chambres.
/// Invariants : le nom n'est pas vide ; les codes de chambre sont uniques.
/// Les capacités et les places occupées ne comptent que les chambres en service.
class Batiment {
  public:
    /// @throws std::invalid_argument si `nom` est vide.
    explicit Batiment(std::string nom);

    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }
    [[nodiscard]] std::span<const Chambre> chambres() const noexcept { return chambres_; }
    [[nodiscard]] std::span<Chambre> chambres() noexcept { return chambres_; }

    /// @throws ErreurResidence si une chambre de ce bâtiment porte déjà ce code.
    void ajouterChambre(Chambre chambre);

    /// Chambre portant ce code, ou nullptr si elle n'existe pas.
    [[nodiscard]] const Chambre* trouver(std::string_view code) const noexcept;
    [[nodiscard]] Chambre* trouver(std::string_view code) noexcept;

    [[nodiscard]] int capaciteTotale() const noexcept;
    [[nodiscard]] int placesOccupees() const noexcept;

  private:
    std::string nom_;
    std::vector<Chambre> chambres_;
};

} // namespace uin::residences
