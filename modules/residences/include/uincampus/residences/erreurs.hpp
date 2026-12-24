#pragma once

#include "uincampus/erreurs.hpp"

namespace uin::residences {

/// Exception métier du module : une règle de gestion des résidences est violée
/// (chambre pleine, chambre hors service, occupant déjà logé...).
/// Dérive de uin::ErreurUIN : un seul `catch (const uin::ErreurUIN&)` suffit à l'application.
/// Les valeurs invalides passées à un constructeur lèvent plutôt std::invalid_argument.
class ErreurResidence final : public uin::ErreurUIN {
  public:
    using uin::ErreurUIN::ErreurUIN;
};

} // namespace uin::residences
