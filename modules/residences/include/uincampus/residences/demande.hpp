#pragma once

#include "uincampus/matricule.hpp"
#include "uincampus/residences/criteres.hpp"

#include <chrono>
#include <optional>
#include <string>

namespace uin::residences {

enum class EtatDemande { EnAttente, Attribuee, Refusee };

/// Demande de logement d'un étudiant, désigné par son matricule.
/// Invariants : date valide ; une demande attribuée a toujours une chambre
/// (désignée par son code), une demande non attribuée n'en a jamais.
class Demande {
  public:
    /// @throws std::invalid_argument si la date est invalide.
    Demande(Matricule matricule, Criteres criteres, std::chrono::year_month_day date);

    [[nodiscard]] const Matricule& matricule() const noexcept { return matricule_; }
    [[nodiscard]] const Criteres& criteres() const noexcept { return criteres_; }
    [[nodiscard]] std::chrono::year_month_day date() const noexcept { return date_; }
    [[nodiscard]] EtatDemande etat() const noexcept { return etat_; }
    [[nodiscard]] const std::optional<std::string>& chambre() const noexcept { return chambre_; }

    /// @throws std::invalid_argument si le code est vide.
    /// @throws ErreurResidence si la demande n'est pas en attente.
    void attribuer(std::string codeChambre);

    /// @throws ErreurResidence si la demande n'est pas en attente.
    void refuser();

    /// Retire la chambre attribuée et remet la demande en attente (ex. : sortie de l'étudiant).
    /// @throws ErreurResidence si la demande n'est pas attribuée.
    void remettreEnAttente();

  private:
    /// @throws ErreurResidence si la demande n'est pas dans l'état `attendu`.
    void exigerEtat(EtatDemande attendu, const char* action) const;

    Matricule matricule_;
    Criteres criteres_;
    std::chrono::year_month_day date_;
    EtatDemande etat_{EtatDemande::EnAttente};
    std::optional<std::string> chambre_;
};

} // namespace uin::residences
