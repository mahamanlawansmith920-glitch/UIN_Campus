#include "uincampus/residences/registre_demandes.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <utility>

namespace uin::residences {

void RegistreDemandes::ajouter(Demande demande)
{
    if (trouver(demande.matricule()) != nullptr) {
        throw ErreurResidence(
            std::format("Registre : une demande existe déjà pour {}", demande.matricule()));
    }
    demandes_.push_back(std::move(demande));
}

const Demande* RegistreDemandes::trouver(const Matricule& matricule) const noexcept
{
    const auto it = std::ranges::find(demandes_, matricule, &Demande::matricule);
    return it == demandes_.end() ? nullptr : &*it;
}

Demande* RegistreDemandes::trouver(const Matricule& matricule) noexcept
{
    return const_cast<Demande*>(std::as_const(*this).trouver(matricule));
}

std::vector<Demande*> RegistreDemandes::enAttente()
{
    std::vector<Demande*> resultat;
    for (Demande& demande : demandes_) {
        if (demande.etat() == EtatDemande::EnAttente) {
            resultat.push_back(&demande);
        }
    }
    return resultat;
}

} // namespace uin::residences
