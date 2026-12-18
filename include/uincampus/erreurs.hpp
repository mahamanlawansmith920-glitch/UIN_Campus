#pragma once

#include <stdexcept>
#include <type_traits>

namespace uin {

class ErreurUIN : public std::runtime_error {
  public:
    using std::runtime_error::runtime_error;
};

class ConflitDonnees final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

class CapaciteAtteinte final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

class SaisieInterrompue final : public ErreurUIN {
  public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue : fin de l'entrée"} {}
};

static_assert(std::is_nothrow_copy_constructible_v<ConflitDonnees>);
static_assert(std::is_nothrow_copy_constructible_v<SaisieInterrompue>);

} // namespace uin