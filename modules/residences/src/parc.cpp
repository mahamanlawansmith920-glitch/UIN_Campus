#include "uincampus/residences/parc.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <utility>

namespace uin::residences {

void Parc::ajouterResidence(Residence residence)
{
    if (std::ranges::find(residences_, residence.nom(), &Residence::nom) != residences_.end()) {
        throw ErreurResidence(std::format("Parc : la résidence {} existe déjà", residence.nom()));
    }
    for (const Batiment& batiment : residence.batiments()) {
        for (const Chambre& chambre : batiment.chambres()) {
            if (trouverChambre(chambre.code()) != nullptr) {
                throw ErreurResidence(
                    std::format("Parc : la chambre {} existe déjà", chambre.code()));
            }
        }
    }
    residences_.push_back(std::move(residence));
}

const Chambre* Parc::trouverChambre(std::string_view code) const noexcept
{
    for (const Residence& residence : residences_) {
        if (const Chambre* chambre = residence.trouver(code)) {
            return chambre;
        }
    }
    return nullptr;
}

Chambre* Parc::trouverChambre(std::string_view code) noexcept
{
    return const_cast<Chambre*>(std::as_const(*this).trouverChambre(code));
}

Chambre* Parc::chercherPlace() noexcept
{
    Chambre* premiereLibre{nullptr};
    for (Residence& residence : residences_) {
        for (Batiment& batiment : residence.batiments()) {
            for (Chambre& chambre : batiment.chambres()) {
                if (!chambre.aUnePlace()) {
                    continue;
                }
                if (chambre.nbOccupants() > 0) {
                    return &chambre; // double à moitié pleine : prioritaire
                }
                if (premiereLibre == nullptr) {
                    premiereLibre = &chambre;
                }
            }
        }
    }
    return premiereLibre;
}

} // namespace uin::residences
