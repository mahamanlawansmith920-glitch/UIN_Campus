#pragma once

#include "uincampus/matricule.hpp"
#include "uincampus/residences/loyer.hpp"
#include "uincampus/residences/parc.hpp"
#include "uincampus/residences/registre_demandes.hpp"
#include "uincampus/residences/sejour.hpp"

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

namespace uin::residences {

/// Suivi des entrées, des sorties et des loyers (RSD-04, RSD-05).
/// Invariants : un étudiant a au plus un séjour actif ; il existe au plus un loyer
/// par étudiant et par mois.
/// Ne possède ni le Parc ni le RegistreDemandes, qui doivent vivre plus longtemps que lui.
/// Garantie des méthodes qui modifient : forte (en cas d'exception, rien n'a changé).
class Suivi {
public:
    Suivi(Parc& parc, const RegistreDemandes& registre) noexcept
        : parc_{parc}, registre_{registre}
    {
    }

    /// Loge l'étudiant (sauf si l'attribution l'a déjà fait) et ouvre son séjour.
    /// @throws std::invalid_argument si la date est invalide.
    /// @throws ErreurResidence si la chambre est inconnue, pleine ou hors service,
    /// si l'étudiant a déjà un séjour actif, ou s'il a été attribué à une autre chambre.
    void enregistrerEntree(const Matricule& matricule,
                           const std::string& codeChambre,
                           std::chrono::year_month_day date,
                           EtatLieux etat);

    /// Clôt le séjour actif et libère la place.
    /// @throws std::invalid_argument si la date est invalide.
    /// @throws ErreurResidence s'il n'y a pas de séjour actif ou si la sortie précède l'entrée.
    void enregistrerSortie(const Matricule& matricule,
                           std::chrono::year_month_day date,
                           EtatLieux etat);

    /// @throws ErreurResidence si ce loyer existe déjà.
    void ajouterLoyer(const Matricule& matricule,
                      std::chrono::year_month mois,
                      std::int64_t montantDuFcfa);

    /// @throws ErreurResidence si le loyer est inconnu ou le paiement refusé.
    void enregistrerPaiement(const Matricule& matricule,
                             std::chrono::year_month mois,
                             std::int64_t montantFcfa);

    /// Reprend un séjour relu d'un fichier (et loge l'étudiant s'il est actif et absent).
    /// @throws ErreurResidence comme enregistrerEntree.
    void restaurerSejour(Sejour sejour);

    /// Reprend un loyer relu d'un fichier.
    /// @throws ErreurResidence si ce loyer existe déjà.
    void restaurerLoyer(Loyer loyer);

    [[nodiscard]] const std::vector<Loyer>& loyers() const noexcept { return loyers_; }
    [[nodiscard]] std::vector<Loyer> impayes() const;
    [[nodiscard]] std::int64_t totalImpayesFcfa() const noexcept;
    [[nodiscard]] const std::vector<Sejour>& sejours() const noexcept { return sejours_; }

private:
    Parc& parc_;
    const RegistreDemandes& registre_;
    std::vector<Sejour> sejours_;
    std::vector<Loyer> loyers_;
};

} // namespace uin::residences
