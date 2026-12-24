#pragma once

namespace uin::residences {

/// Critères d'une demande de logement (objet valeur).
/// Invariants : distance >= 0 ; niveau social de 0 (aucune difficulté) à 3 (très défavorisé) ;
/// moyenne de 0 à 20.
class Criteres {
  public:
    static constexpr int niveauSocialMax{3};
    static constexpr double moyenneMax{20.0};

    /// @throws std::invalid_argument si une valeur est hors limites.
    Criteres(int distanceKm, int niveauSocial, double moyenne);

    [[nodiscard]] int distanceKm() const noexcept { return distanceKm_; }
    [[nodiscard]] int niveauSocial() const noexcept { return niveauSocial_; }
    [[nodiscard]] double moyenne() const noexcept { return moyenne_; }

  private:
    int distanceKm_;
    int niveauSocial_;
    double moyenne_;
};

} // namespace uin::residences
