#include "uincampus/residences/loyer.hpp"

#include <utility>

namespace uin::residences {

Loyer::Loyer(std::string matricule, std::string mois, std::int64_t montantDuFcfa)
    : matricule_(std::move(matricule))
    , mois_(std::move(mois))
    , montantDuFcfa_(montantDuFcfa)
{
    if (matricule_.empty()) {
        throw ErreurResidence("Le matricule du loyer ne peut pas etre vide.");
    }
    if (mois_.empty()) {
        throw ErreurResidence("Le mois du loyer ne peut pas etre vide.");
    }
    if (montantDuFcfa_ < 0) {
        throw ErreurResidence("Le montant du loyer ne peut pas etre negatif.");
    }
}

void Loyer::enregistrerPaiement(std::int64_t montantFcfa)
{
    if (montantFcfa <= 0) {
        throw ErreurResidence("Le paiement doit etre strictement positif.");
    }
    if (montantFcfa > resteAPayerFcfa()) {
        throw ErreurResidence("Le paiement depasse le reste a payer.");
    }
    montantPayeFcfa_ += montantFcfa;
}

} // namespace uin::residences