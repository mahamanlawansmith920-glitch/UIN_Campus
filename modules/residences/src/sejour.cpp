#include "uincampus/residences/sejour.hpp"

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
    if (matricule_.empty()) {
        throw ErreurResidence("Le matricule du sejour ne peut pas etre vide.");
    }
    if (codeChambre_.empty()) {
        throw ErreurResidence("Le code de la chambre du sejour ne peut pas etre vide.");
    }
    if (dateEntree_.empty()) {
        throw ErreurResidence("La date d'entree du sejour ne peut pas etre vide.");
    }
}

void Sejour::cloturer(std::string dateSortie, EtatLieux etatSortie)
{
    if (!actif_) {
        throw ErreurResidence("Impossible de cloturer un sejour deja termine.");
    }
    if (dateSortie.empty()) {
        throw ErreurResidence("La date de sortie ne peut pas etre vide.");
    }
    dateSortie_ = std::move(dateSortie);
    etatSortie_ = etatSortie;
    actif_ = false;
}

} // namespace uin::residences