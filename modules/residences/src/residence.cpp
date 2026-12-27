#include "uincampus/residences/residence.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace uin::residences {

Residence::Residence(std::string nom) : nom_{std::move(nom)}
{
    if (nom_.empty()) {
        throw std::invalid_argument("Residence : le nom est obligatoire");
    }
}

void Residence::ajouterBatiment(Batiment batiment)
{
    if (std::ranges::find(batiments_, batiment.nom(), &Batiment::nom) != batiments_.end()) {
        throw ErreurResidence(
            std::format("Résidence {} : le bâtiment {} existe déjà", nom_, batiment.nom()));
    }
    batiments_.push_back(std::move(batiment));
}

const Chambre* Residence::trouver(std::string_view code) const noexcept
{
    for (const Batiment& batiment : batiments_) {
        if (const Chambre* chambre = batiment.trouver(code)) {
            return chambre;
        }
    }
    return nullptr;
}

Chambre* Residence::trouver(std::string_view code) noexcept
{
    return const_cast<Chambre*>(std::as_const(*this).trouver(code));
}

int Residence::capaciteTotale() const noexcept
{
    return std::accumulate(batiments_.begin(), batiments_.end(), 0,
                           [](int total, const Batiment& b) { return total + b.capaciteTotale(); });
}

int Residence::placesOccupees() const noexcept
{
    return std::accumulate(batiments_.begin(), batiments_.end(), 0,
                           [](int total, const Batiment& b) { return total + b.placesOccupees(); });
}

double Residence::tauxOccupation() const noexcept
{
    const int capacite = capaciteTotale();
    return capacite == 0 ? 0.0 : static_cast<double>(placesOccupees()) / capacite;
}

} // namespace uin::residences
