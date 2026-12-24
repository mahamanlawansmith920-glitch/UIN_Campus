#pragma once

#include "uincampus/residences/residence.hpp"

#include <span>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Ensemble des résidences de l'université.
/// Invariants : noms de résidence uniques ; codes de chambre uniques dans tout le parc.
class Parc {
  public:
    [[nodiscard]] std::span<const Residence> residences() const noexcept { return residences_; }

    /// @throws ErreurResidence si le nom de la résidence ou un code de chambre existe déjà dans le
    /// parc. En cas d'échec, le parc n'est pas modifié.
    void ajouterResidence(Residence residence);

    /// Chambre portant ce code dans tout le parc, ou nullptr.
    /// Les pointeurs rendus restent valides jusqu'à l'appel suivant de ajouterResidence.
    [[nodiscard]] const Chambre* trouverChambre(std::string_view code) const noexcept;
    [[nodiscard]] Chambre* trouverChambre(std::string_view code) noexcept;

    /// Chambre où loger un étudiant, ou nullptr s'il n'y en a plus. Une double à moitié pleine est
    /// préférée (on remplit avant d'ouvrir une chambre vide) ; à défaut, la première place libre.
    [[nodiscard]] Chambre* chercherPlace() noexcept;

  private:
    std::vector<Residence> residences_;
};

} // namespace uin::residences
