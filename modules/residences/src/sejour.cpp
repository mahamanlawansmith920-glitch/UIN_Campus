#include "uincampus/residences/sejour.hpp"

#include "uincampus/matricule.hpp"
#include "uincampus/residences/dates.hpp"

#include <utility>

namespace uin::residences {

std::string_view toString(EtatLieux etat) noexcept
{
    switch (etat) {
    case EtatLieux::Bon:
        return "Bon";
    case EtatLieux::Moyen:
        return "Moyen";
    case EtatLieux::Degrade:
        return "Degrade";
    }
    return "Inconnu";
}

Sejour::Sejour(std::string matricule,
               std::string codeChambre,
               std::string dateEntree,
               EtatLieux etatEntree)
    : matricule_(std::move(matricule))
    , codeChambre_(std::move(codeChambre))
    , dateEntree_(std::move(dateEntree))
    , etatEntree_(etatEntree)
{
    if (!Matricule::estValide(matricule_)) {
        throw ErreurResidence("Le matricule du sejour est invalide.");
    }
    if (codeChambre_.empty()) {
        throw ErreurResidence("Le code de la chambre du sejour ne peut pas etre vide.");
    }
    if (!dateValide(dateEntree_)) {
        throw ErreurResidence("La date d'entree du sejour est invalide (AAAA-MM-JJ).");
    }
}

void Sejour::cloturer(std::string dateSortie, EtatLieux etatSortie)
{
    if (!actif_) {
        throw ErreurResidence("Impossible de cloturer un sejour deja termine.");
    }
    if (!dateValide(dateSortie)) {
        throw ErreurResidence("La date de sortie est invalide (AAAA-MM-JJ).");
    }
    // L'ordre des textes AAAA-MM-JJ est l'ordre des dates.
    if (dateSortie < dateEntree_) {
        throw ErreurResidence("La date de sortie precede la date d'entree.");
    }
    dateSortie_ = std::move(dateSortie);
    etatSortie_ = etatSortie;
    actif_ = false;
}

} // namespace uin::residences