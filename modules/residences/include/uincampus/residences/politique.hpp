#pragma once

#include "uincampus/residences/demande.hpp"

#include <string>
#include <vector>

namespace uin::residences {

/// Politique d'attribution (patron Stratégie) : donne un score à chaque demande, puis les classe.
/// Idiome NVI : score() et classer() sont publiques et non virtuelles ; une politique concrète ne
/// définit que calculerScore() et nom(). Le départage des égalités est donc écrit une seule fois,
/// identique pour toutes les politiques : score décroissant, puis date de demande la plus
/// ancienne, puis matricule dans l'ordre alphabétique. Le classement est déterministe.
class PolitiqueAttribution {
  public:
    PolitiqueAttribution() = default;
    virtual ~PolitiqueAttribution() = default;

    // Classe de base polymorphe : copie interdite (pas de découpage).
    PolitiqueAttribution(const PolitiqueAttribution&) = delete;
    PolitiqueAttribution& operator=(const PolitiqueAttribution&) = delete;

    [[nodiscard]] virtual std::string nom() const = 0;

    /// Plus le score est haut, plus la demande est prioritaire.
    [[nodiscard]] double score(const Demande& demande) const { return calculerScore(demande); }

    /// Demandes de la plus prioritaire à la moins prioritaire.
    [[nodiscard]] std::vector<Demande*> classer(std::vector<Demande*> demandes) const;

  private:
    [[nodiscard]] virtual double calculerScore(const Demande& demande) const = 0;
};

/// Priorité aux étudiants dont le domicile est le plus éloigné : score = distance en km.
class PolitiqueDistance final : public PolitiqueAttribution {
  public:
    [[nodiscard]] std::string nom() const override { return "Distance du domicile"; }

  private:
    [[nodiscard]] double calculerScore(const Demande& demande) const override;
};

/// Priorité aux situations sociales les plus difficiles : score = niveau social (0 à 3).
class PolitiqueSociale final : public PolitiqueAttribution {
  public:
    [[nodiscard]] std::string nom() const override { return "Situation sociale"; }

  private:
    [[nodiscard]] double calculerScore(const Demande& demande) const override;
};

/// Politique configurable : somme pondérée de trois critères ramenés entre 0 et 1 (distance
/// plafonnée à `distanceReferenceKm`, niveau social sur 3, moyenne sur 20).
/// Invariants : poids >= 0 et au moins un poids > 0.
class PolitiqueMixte final : public PolitiqueAttribution {
  public:
    static constexpr double distanceReferenceKm{500.0};

    /// @throws std::invalid_argument si un poids est négatif ou si tous les poids sont nuls.
    PolitiqueMixte(double poidsDistance, double poidsSocial, double poidsMerite);

    [[nodiscard]] std::string nom() const override { return "Politique mixte"; }

  private:
    [[nodiscard]] double calculerScore(const Demande& demande) const override;

    double poidsDistance_;
    double poidsSocial_;
    double poidsMerite_;
};

} // namespace uin::residences
