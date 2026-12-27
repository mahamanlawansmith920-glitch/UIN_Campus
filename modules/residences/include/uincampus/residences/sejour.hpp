#pragma once

#include "uincampus/residences/ErreursResidence.hpp"

#include <string>
#include <string_view>

namespace uin::residences {

enum class EtatLieux {
    Bon,
    Moyen,
    Degrade
};

/// Convertit un état des lieux en texte lisible.
[[nodiscard]] std::string_view toString(EtatLieux etat) noexcept;
 
    /// Séjour d'un étudiant dans une chambre, de l'entrée à la sortie.
    /// Invariant : un séjour clos a une date de sortie ; un séjour actif n'en a pas.
    /// Le matricule et les dates sont valides ; la sortie ne précède pas l'entrée.
class Sejour {
public:
    Sejour(std::string matricule,
           std::string codeChambre,
           std::string dateEntree,
           EtatLieux etatEntree);

    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] const std::string& codeChambre() const noexcept { return codeChambre_; }
    [[nodiscard]] const std::string& dateEntree() const noexcept { return dateEntree_; }
    [[nodiscard]] EtatLieux etatEntree() const noexcept { return etatEntree_; }

    [[nodiscard]] bool estActif() const noexcept { return actif_; }
    [[nodiscard]] const std::string& dateSortie() const noexcept { return dateSortie_; }
    [[nodiscard]] EtatLieux etatSortie() const noexcept { return etatSortie_; }

    /// Enregistre la sortie de l'étudiant avec l'état des lieux de sortie.
    /// Lance ErreurResidence si le séjour est déjà clos ou si dateSortie est invalide
    /// ou antérieure à la date d'entrée.
    void cloturer(std::string dateSortie, EtatLieux etatSortie);

private:
    std::string matricule_;
    std::string codeChambre_;
    std::string dateEntree_;
    EtatLieux etatEntree_{EtatLieux::Bon};

    bool actif_{true};
    std::string dateSortie_;
    EtatLieux etatSortie_{EtatLieux::Bon};
};

} // namespace uin::residences