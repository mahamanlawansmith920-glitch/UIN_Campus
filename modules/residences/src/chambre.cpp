#include "uincampus/residences/chambre.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin::residences {

Chambre::Chambre(std::string code, TypeChambre type) : code_{std::move(code)}, type_{type}
{
    if (code_.empty()) {
        throw std::invalid_argument("Chambre : le code est obligatoire");
    }
}

int Chambre::capacite() const noexcept
{
    return type_ == TypeChambre::Double ? 2 : 1;
}

int Chambre::nbOccupants() const noexcept
{
    return static_cast<int>(occupants_.size());
}

int Chambre::placesLibres() const noexcept
{
    return capacite() - nbOccupants();
}

bool Chambre::aUnePlace() const noexcept
{
    return etat_ == EtatChambre::Disponible && placesLibres() > 0;
}

void Chambre::loger(const Matricule& matricule)
{
    // Toutes les vérifications précèdent la modification : garantie forte.
    if (etat_ == EtatChambre::HorsService) {
        throw ErreurResidence(std::format("Chambre {} : hors service", code_));
    }
    if (placesLibres() == 0) {
        throw ErreurResidence(std::format("Chambre {} : pleine", code_));
    }
    if (position(matricule) != occupants_.end()) {
        throw ErreurResidence(std::format("Chambre {} : {} y est déjà logé", code_, matricule));
    }
    occupants_.push_back(matricule);
}

void Chambre::liberer(const Matricule& matricule)
{
    const auto it = position(matricule);
    if (it == occupants_.end()) {
        throw ErreurResidence(std::format("Chambre {} : {} n'y est pas logé", code_, matricule));
    }
    occupants_.erase(it);
}

void Chambre::mettreHorsService()
{
    if (!occupants_.empty()) {
        throw ErreurResidence(
            std::format("Chambre {} : occupée, impossible de la mettre hors service", code_));
    }
    etat_ = EtatChambre::HorsService;
}

void Chambre::remettreEnService() noexcept
{
    etat_ = EtatChambre::Disponible;
}

std::vector<Matricule>::const_iterator Chambre::position(const Matricule& matricule) const
{
    return std::ranges::find(occupants_, matricule);
}

} // namespace uin::residences
