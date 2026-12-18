#include "uincampus/promotion.hpp"
#include "uincampus/calculs.hpp"
#include "uincampus/erreurs.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Promotion::Promotion(std::string nom) : nom_{std::move(nom)}
{
    if (nom_.empty()) {
        throw std::invalid_argument("Promotion : le nom est obligatoire");
    }
}

void Promotion::inscrire(Etudiant etudiant)
{
    if (etudiants_.size() >= effectifMax) {
        throw CapaciteAtteinte{
            std::format("{} : effectif maximal atteint ({} étudiants)", nom_, effectifMax)};
    }
    if (estInscrit(etudiant.matricule().texte())) {
        throw ConflitDonnees{
            std::format("Le matricule {} est déjà inscrit en {}", etudiant.matricule(), nom_)};
    }
    etudiants_.push_back(std::move(etudiant));
}

bool Promotion::estInscrit(std::string_view matricule) const
{
    return chercher(matricule) != nullptr;
}

const Etudiant* Promotion::chercher(std::string_view matricule) const
{
    for (const Etudiant& etudiant : etudiants_) {
        if (etudiant.matricule() == matricule) {
            return &etudiant;
        }
    }
    return nullptr;
}

Etudiant Promotion::retirer(std::string_view matricule)
{
    for (auto it = etudiants_.begin(); it != etudiants_.end(); ++it) {
        if (it->matricule() == matricule) {
            Etudiant extrait = std::move(*it);
            etudiants_.erase(it);
            return extrait;
        }
    }
    throw std::out_of_range(
        std::format("Matricule {} introuvable dans la promotion {}", matricule, nom_));
}

auto Promotion::classement() const -> std::vector<LigneClassement>
{
    std::vector<const Etudiant*> tries;
    tries.reserve(etudiants_.size());
    for (const Etudiant& e : etudiants_) {
        if (e.aDesResultats()) {
            tries.push_back(&e);
        }
    }

    std::ranges::stable_sort(
        tries, [](const Etudiant* a, const Etudiant* b) { return a->moyenne() > b->moyenne(); });

    std::vector<LigneClassement> lignes;
    lignes.reserve(tries.size());
    for (std::size_t i{0}; i < tries.size(); ++i) {
        const bool exAequo =
            i > 0 && arrondir(tries[i]->moyenne()) == arrondir(tries[i - 1]->moyenne());
        const int rang = exAequo ? lignes.back().rang : static_cast<int>(i) + 1;
        lignes.push_back(LigneClassement{.rang = rang, .etudiant = tries[i]});
    }
    return lignes;
}

} // namespace uin
