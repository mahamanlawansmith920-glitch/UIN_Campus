#pragma once

#include <compare>
#include <iosfwd>

namespace uin::residences {

/// Somme d'argent entière, en francs CFA (objet valeur).
/// Invariant : la valeur n'est jamais négative.
class Montant {
  public:
    /// Montant nul.
    Montant() noexcept = default;

    /// @throws std::invalid_argument si `francs` est négatif.
    explicit Montant(long long francs);

    [[nodiscard]] long long francs() const noexcept { return francs_; }

    /// @throws std::overflow_error si la somme dépasse la capacité du type.
    [[nodiscard]] Montant operator+(Montant autre) const;

    /// @throws std::invalid_argument si le résultat serait négatif.
    [[nodiscard]] Montant operator-(Montant autre) const;

    // Génère aussi ==, !=, <, <=, >, >=.
    [[nodiscard]] auto operator<=>(const Montant&) const noexcept = default;

  private:
    long long francs_{0};
};

/// Écrit le montant sous la forme « 25000 FCFA ».
std::ostream& operator<<(std::ostream& flux, Montant montant);

} // namespace uin::residences
