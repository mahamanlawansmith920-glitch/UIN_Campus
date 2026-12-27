#pragma once

#include "uincampus/residences/ErreursResidence.hpp"
#include "uincampus/residences/montant.hpp"

#include <cstdint>
#include <string>

namespace uin::residences {

    /// Loyer mensuel d'un étudiant, en francs CFA entiers.
    /// Invariant : matricule et mois valides ; 0 <= montant payé <= montant dû.
class Loyer {
public:
    Loyer(std::string matricule, std::string mois, std::int64_t montantDuFcfa);

    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] const std::string& mois() const noexcept { return mois_; }

    [[nodiscard]] std::int64_t montantDuFcfa() const noexcept { return montantDuFcfa_; }
    [[nodiscard]] std::int64_t montantPayeFcfa() const noexcept { return montantPayeFcfa_; }
    [[nodiscard]] std::int64_t resteAPayerFcfa() const noexcept
    {
        return montantDuFcfa_ - montantPayeFcfa_;
    }

    [[nodiscard]] bool estRegle() const noexcept { return montantPayeFcfa_ == montantDuFcfa_; }
    [[nodiscard]] bool aImpaye() const noexcept { return montantPayeFcfa_ < montantDuFcfa_; }

    /// Enregistre un paiement partiel ou total en francs CFA entiers.
    /// Lance ErreurResidence si le montant est <= 0 ou dépasse le reste à payer,
    /// sans modifier l'objet (garantie forte).
    void enregistrerPaiement(std::int64_t montantFcfa);

private:
    std::string matricule_;
    std::string mois_;
    std::int64_t montantDuFcfa_{0};
    std::int64_t montantPayeFcfa_{0};
};

} // namespace uin::residences