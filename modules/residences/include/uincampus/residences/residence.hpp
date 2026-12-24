#pragma once

#include "uincampus/residences/batiment.hpp"

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Résidence universitaire : regroupe des bâtiments.
/// Invariants : le nom n'est pas vide ; les noms de bâtiment sont uniques.
class Residence {
  public:
    /// @throws std::invalid_argument si `nom` est vide.
    explicit Residence(std::string nom);

    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }
    [[nodiscard]] std::span<const Batiment> batiments() const noexcept { return batiments_; }
    [[nodiscard]] std::span<Batiment> batiments() noexcept { return batiments_; }

    /// @throws ErreurResidence si un bâtiment de cette résidence porte déjà ce nom.
    void ajouterBatiment(Batiment batiment);

    /// Chambre portant ce code dans n'importe quel bâtiment, ou nullptr.
    [[nodiscard]] const Chambre* trouver(std::string_view code) const noexcept;
    [[nodiscard]] Chambre* trouver(std::string_view code) noexcept;

    [[nodiscard]] int capaciteTotale() const noexcept;
    [[nodiscard]] int placesOccupees() const noexcept;

    /// Places occupées / capacité, entre 0 et 1 (0 s'il n'y a aucune capacité).
    [[nodiscard]] double tauxOccupation() const noexcept;

  private:
    std::string nom_;
    std::vector<Batiment> batiments_;
};

} // namespace uin::residences
