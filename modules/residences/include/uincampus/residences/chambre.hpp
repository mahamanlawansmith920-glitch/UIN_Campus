#pragma once

#include "uincampus/matricule.hpp"

#include <string>
#include <vector>

namespace uin::residences {

enum class TypeChambre { Simple, Double };
enum class EtatChambre { Disponible, HorsService };

/// Chambre d'une résidence, occupée par des étudiants identifiés par leur matricule (uin::Matricule
/// du socle). Invariants : le code n'est pas vide ; 0 <= occupants <= capacité (1 pour une simple,
/// 2 pour une double) ; pas de doublon parmi les occupants ; une chambre hors service
/// n'a aucun occupant.
/// Garantie des méthodes qui modifient la chambre : forte (en cas d'exception, rien n'a changé).
class Chambre {
  public:
    /// @throws std::invalid_argument si `code` est vide.
    Chambre(std::string code, TypeChambre type);

    [[nodiscard]] const std::string& code() const noexcept { return code_; }
    [[nodiscard]] TypeChambre type() const noexcept { return type_; }
    [[nodiscard]] EtatChambre etat() const noexcept { return etat_; }
    [[nodiscard]] const std::vector<Matricule>& occupants() const noexcept { return occupants_; }

    /// Déduite du type : 1 pour une simple, 2 pour une double.
    [[nodiscard]] int capacite() const noexcept;
    [[nodiscard]] int nbOccupants() const noexcept;
    [[nodiscard]] int placesLibres() const noexcept;

    /// Vrai si la chambre est disponible et qu'il reste au moins une place.
    [[nodiscard]] bool aUnePlace() const noexcept;

    /// @throws ErreurResidence si la chambre est hors service, pleine, ou si l'étudiant y est déjà.
    void loger(const Matricule& matricule);

    /// @throws ErreurResidence si l'étudiant n'occupe pas cette chambre.
    void liberer(const Matricule& matricule);

    /// @throws ErreurResidence si la chambre est occupée.
    void mettreHorsService();
    void remettreEnService() noexcept;

  private:
    [[nodiscard]] std::vector<Matricule>::const_iterator position(const Matricule& matricule) const;

    std::string code_;
    TypeChambre type_;
    EtatChambre etat_{EtatChambre::Disponible};
    std::vector<Matricule> occupants_;
};

} // namespace uin::residences
