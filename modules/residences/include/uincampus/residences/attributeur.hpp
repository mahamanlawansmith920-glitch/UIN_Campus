#pragma once

#include "uincampus/residences/parc.hpp"
#include "uincampus/residences/politique.hpp"
#include "uincampus/residences/registre_demandes.hpp"

#include <expected>
#include <string>
#include <vector>

namespace uin::residences {

/// Résultat d'une campagne d'attribution, en matricules.
struct RapportAttribution {
    std::vector<Matricule> attribuees;
    std::vector<Matricule> nonServies; ///< demandes restées en attente faute de place
};

/// Attribue les chambres du parc aux demandes en attente selon une politique.
/// N'a aucun état propre : le parc et le registre appartiennent à l'application, qui doit les
/// garder en vie plus longtemps que l'attributeur.
class Attributeur {
  public:
    Attributeur(Parc& parc, RegistreDemandes& registre) noexcept : parc_{parc}, registre_{registre}
    {
    }

    /// Attribue une chambre à une demande. Ne pas trouver de chambre est une situation attendue,
    /// pas une anomalie : le résultat porte alors un message clair et rien n'a changé (la demande
    /// reste en attente, le parc est intact). En cas de succès, la chambre est lisible dans
    /// `demande.chambre()`.
    /// Garantie forte : la demande est attribuée en entier ou pas du tout.
    /// @throws ErreurResidence si la demande n'est pas en attente.
    [[nodiscard]] std::expected<void, std::string> attribuerDemande(Demande& demande);

    /// Sert les demandes en attente dans l'ordre de la politique, tant qu'il reste de la place.
    /// Les demandes sans chambre restent en attente et figurent dans `nonServies`.
    RapportAttribution attribuer(const PolitiqueAttribution& politique);

  private:
    Parc& parc_;
    RegistreDemandes& registre_;
};

} // namespace uin::residences
