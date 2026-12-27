#include "uincampus/residences/demande.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <format>
#include <stdexcept>
#include <utility>

namespace uin::residences {

Demande::Demande(Matricule matricule, Criteres criteres, std::chrono::year_month_day date)
    : matricule_{std::move(matricule)}, criteres_{criteres}, date_{date}
{
    if (!date_.ok()) {
        throw std::invalid_argument(std::format("Demande {} : la date est invalide", matricule_));
    }
}

void Demande::attribuer(std::string codeChambre)
{
    if (codeChambre.empty()) {
        throw std::invalid_argument("Demande : le code de chambre est obligatoire");
    }
    exigerEtat(EtatDemande::EnAttente, "attribuer une chambre");
    chambre_ = std::move(codeChambre);
    etat_ = EtatDemande::Attribuee;
}

void Demande::refuser()
{
    exigerEtat(EtatDemande::EnAttente, "refuser");
    etat_ = EtatDemande::Refusee;
}

void Demande::remettreEnAttente()
{
    exigerEtat(EtatDemande::Attribuee, "remettre en attente");
    chambre_.reset();
    etat_ = EtatDemande::EnAttente;
}

void Demande::exigerEtat(EtatDemande attendu, const char* action) const
{
    if (etat_ != attendu) {
        throw ErreurResidence(
            std::format("Demande {} : impossible de {} dans cet état", matricule_, action));
    }
}

} // namespace uin::residences
