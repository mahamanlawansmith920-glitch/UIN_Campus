#include "uincampus/residences/attributeur.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <format>
#include <utility>

namespace uin::residences {

std::expected<void, std::string> Attributeur::attribuerDemande(Demande& demande)
{
    if (demande.etat() != EtatDemande::EnAttente) {
        throw ErreurResidence(
            std::format("Demande {} : n'est pas en attente", demande.matricule()));
    }
    Chambre* chambre = parc_.chercherPlace();
    if (chambre == nullptr) {
        return std::unexpected(
            std::format("Aucune chambre disponible pour {}", demande.matricule()));
    }
    // La copie (allocation) précède la première modification ; ensuite plus rien ne peut échouer :
    // loger() a une place garantie et attribuer() reçoit une demande en attente.
    std::string code = chambre->code();
    chambre->loger(demande.matricule());
    demande.attribuer(std::move(code));
    return {};
}

RapportAttribution Attributeur::attribuer(const PolitiqueAttribution& politique)
{
    const std::vector<Demande*> aServir = politique.classer(registre_.enAttente());

    RapportAttribution rapport;
    // Réservé d'avance pour que les push_back ci-dessous ne puissent pas échouer après une
    // modification.
    rapport.attribuees.reserve(aServir.size());
    rapport.nonServies.reserve(aServir.size());

    for (Demande* demande : aServir) {
        (attribuerDemande(*demande) ? rapport.attribuees : rapport.nonServies)
            .push_back(demande->matricule());
    }
    return rapport;
}

} // namespace uin::residences
