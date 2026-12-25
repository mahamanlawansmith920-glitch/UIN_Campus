#pragma once

#include "uincampus/residences/demande.hpp"

#include <span>
#include <vector>

namespace uin::residences {

/// Registre des demandes de logement. Invariant : une seule demande par matricule.
/// Les pointeurs rendus restent valides jusqu'au prochain appel de ajouter.
class RegistreDemandes {
  public:
    [[nodiscard]] std::span<const Demande> toutes() const noexcept { return demandes_; }

    /// @throws ErreurResidence si une demande existe déjà pour ce matricule.
    void ajouter(Demande demande);

    /// Demande de cet étudiant, ou nullptr.
    [[nodiscard]] const Demande* trouver(const Matricule& matricule) const noexcept;
    [[nodiscard]] Demande* trouver(const Matricule& matricule) noexcept;

    /// Demandes en attente, dans l'ordre d'enregistrement.
    [[nodiscard]] std::vector<Demande*> enAttente();

  private:
    std::vector<Demande> demandes_;
};

} // namespace uin::residences
