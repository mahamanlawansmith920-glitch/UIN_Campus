#include "uincampus/residences/criteres.hpp"

#include <stdexcept>

namespace uin::residences {

Criteres::Criteres(int distanceKm, int niveauSocial, double moyenne)
    : distanceKm_{distanceKm}, niveauSocial_{niveauSocial}, moyenne_{moyenne}
{
    if (distanceKm_ < 0) {
        throw std::invalid_argument("Criteres : la distance ne peut pas être négative");
    }
    if (niveauSocial_ < 0 || niveauSocial_ > niveauSocialMax) {
        throw std::invalid_argument("Criteres : le niveau social doit être compris entre 0 et 3");
    }
    if (!(moyenne_ >= 0.0 && moyenne_ <= moyenneMax)) { // la forme refuse aussi NaN
        throw std::invalid_argument("Criteres : la moyenne doit être comprise entre 0 et 20");
    }
}

} // namespace uin::residences
