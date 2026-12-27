#include "uincampus/residences/batiment.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin::residences {

Batiment::Batiment(std::string nom) : nom_{std::move(nom)}
{
    if (nom_.empty()) {
        throw std::invalid_argument("Batiment : le nom est obligatoire");
    }
}

void Batiment::ajouterChambre(Chambre chambre)
{
    if (trouver(chambre.code()) != nullptr) {
        throw ErreurResidence(
            std::format("Bâtiment {} : la chambre {} existe déjà", nom_, chambre.code()));
    }
    chambres_.push_back(std::move(chambre));
}

const Chambre* Batiment::trouver(std::string_view code) const noexcept
{
    const auto it = std::ranges::find(chambres_, code, &Chambre::code);
    return it == chambres_.end() ? nullptr : &*it;
}

Chambre* Batiment::trouver(std::string_view code) noexcept
{
    return const_cast<Chambre*>(
        std::as_const(*this).trouver(code)); // évite de dupliquer la recherche
}

int Batiment::capaciteTotale() const noexcept
{
    int total{0};
    for (const Chambre& chambre : chambres_) {
        if (chambre.etat() == EtatChambre::Disponible) {
            total += chambre.capacite();
        }
    }
    return total;
}

int Batiment::placesOccupees() const noexcept
{
    int total{0};
    for (const Chambre& chambre : chambres_) {
        total += chambre.nbOccupants();
    }
    return total;
}

} // namespace uin::residences
