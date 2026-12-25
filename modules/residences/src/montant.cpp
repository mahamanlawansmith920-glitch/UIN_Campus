#include "uincampus/residences/montant.hpp"

#include <limits>
#include <ostream>
#include <stdexcept>

namespace uin::residences {

Montant::Montant(long long francs) : francs_{francs}
{
    if (francs_ < 0) {
        throw std::invalid_argument("Montant : une somme ne peut pas être négative");
    }
}

Montant Montant::operator+(Montant autre) const
{
    if (francs_ > std::numeric_limits<long long>::max() - autre.francs_) {
        throw std::overflow_error("Montant : dépassement de capacité");
    }
    return Montant{francs_ + autre.francs_};
}

Montant Montant::operator-(Montant autre) const
{
    if (autre.francs_ > francs_) {
        throw std::invalid_argument("Montant : le résultat serait négatif");
    }
    return Montant{francs_ - autre.francs_};
}

std::ostream& operator<<(std::ostream& flux, Montant montant)
{
    return flux << montant.francs() << " FCFA";
}

} // namespace uin::residences
