#include "uincampus/residences/suivi.hpp"

#include "uincampus/residences/ErreursResidence.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin::residences {

namespace {

/// Date au format AAAA-MM-JJ, celui que Sejour conserve.
std::string texteDate(std::chrono::year_month_day date)
{
    if (!date.ok()) {
        throw std::invalid_argument("Suivi : date invalide");
    }
    return std::format("{:%F}", date);
}

/// Mois au format AAAA-MM, celui que Loyer conserve.
std::string texteMois(std::chrono::year_month mois)
{
    if (!mois.ok()) {
        throw std::invalid_argument("Suivi : mois invalide");
    }
    return std::format("{:%Y-%m}", mois);
}

/// Séjour actif de l'étudiant, ou end() s'il n'en a pas.
auto sejourActif(std::vector<Sejour>& sejours, const std::string& matricule)
{
    return std::ranges::find_if(sejours, [&](const Sejour& s) {
        return s.estActif() && s.matricule() == matricule;
    });
}

auto loyerDe(std::vector<Loyer>& loyers, const std::string& matricule, const std::string& mois)
{
    return std::ranges::find_if(loyers, [&](const Loyer& l) {
        return l.matricule() == matricule && l.mois() == mois;
    });
}

} // namespace

void Suivi::enregistrerEntree(const Matricule& matricule,
                              const std::string& codeChambre,
                              std::chrono::year_month_day date,
                              EtatLieux etat)
{
    restaurerSejour(Sejour{matricule.texte(), codeChambre, texteDate(date), etat});
}

void Suivi::restaurerSejour(Sejour sejour)
{
    // Un séjour clos fait partie de l'historique : il n'occupe aucune place.
    if (!sejour.estActif()) {
        sejours_.push_back(std::move(sejour));
        return;
    }
    const std::string& id = sejour.matricule();
    const std::string& codeChambre = sejour.codeChambre();
    const Matricule matricule{id};

    if (sejourActif(sejours_, id) != sejours_.end()) {
        throw ErreurResidence(std::format("{} a déjà un séjour en cours", id));
    }
    const auto* demande = registre_.trouver(matricule);
    if (demande != nullptr && demande->etat() == EtatDemande::Attribuee
        && *demande->chambre() != codeChambre) {
        throw ErreurResidence(std::format("{} est attribué à la chambre {}", id, *demande->chambre()));
    }
    auto* chambre = parc_.trouverChambre(codeChambre);
    if (chambre == nullptr) {
        throw ErreurResidence(std::format("Chambre {} inconnue", codeChambre));
    }

    // Réserver avant de loger : ensuite, l'ajout du séjour ne peut plus échouer.
    sejours_.reserve(sejours_.size() + 1);
    // L'Attributeur loge déjà l'étudiant : ne pas le loger deux fois.
    if (std::ranges::find(chambre->occupants(), matricule) == chambre->occupants().end()) {
        chambre->loger(matricule);
    }
    sejours_.push_back(std::move(sejour));
}

void Suivi::enregistrerSortie(const Matricule& matricule,
                              std::chrono::year_month_day date,
                              EtatLieux etat)
{
    const std::string id = std::format("{}", matricule);
    const std::string sortie = texteDate(date);

    const auto it = sejourActif(sejours_, id);
    if (it == sejours_.end()) {
        throw ErreurResidence(std::format("{} n'a pas de séjour en cours", id));
    }
    // L'ordre des textes AAAA-MM-JJ est l'ordre des dates.
    if (sortie < it->dateEntree()) {
        throw ErreurResidence("La date de sortie précède la date d'entrée");
    }
    auto* chambre = parc_.trouverChambre(it->codeChambre());
    if (chambre == nullptr) {
        throw ErreurResidence(std::format("Chambre {} inconnue", it->codeChambre()));
    }

    Sejour clos = *it;
    clos.cloturer(sortie, etat);
    chambre->liberer(matricule);
    *it = std::move(clos);
}

void Suivi::ajouterLoyer(const Matricule& matricule,
                         std::chrono::year_month mois,
                         std::int64_t montantDuFcfa)
{
    const std::string id = std::format("{}", matricule);
    const std::string periode = texteMois(mois);
    if (loyerDe(loyers_, id, periode) != loyers_.end()) {
        throw ErreurResidence(std::format("Loyer de {} déjà enregistré pour {}", periode, id));
    }
    loyers_.emplace_back(id, periode, montantDuFcfa);
}

void Suivi::enregistrerPaiement(const Matricule& matricule,
                                std::chrono::year_month mois,
                                std::int64_t montantFcfa)
{
    const std::string id = std::format("{}", matricule);
    const std::string periode = texteMois(mois);
    const auto it = loyerDe(loyers_, id, periode);
    if (it == loyers_.end()) {
        throw ErreurResidence(std::format("Aucun loyer de {} pour {}", periode, id));
    }
    it->enregistrerPaiement(montantFcfa);
}

void Suivi::restaurerLoyer(Loyer loyer)
{
    if (loyerDe(loyers_, loyer.matricule(), loyer.mois()) != loyers_.end()) {
        throw ErreurResidence(
            std::format("Loyer de {} déjà enregistré pour {}", loyer.mois(), loyer.matricule()));
    }
    loyers_.push_back(std::move(loyer));
}

std::vector<Loyer> Suivi::impayes() const
{
    std::vector<Loyer> resultat;
    std::ranges::copy_if(loyers_, std::back_inserter(resultat), &Loyer::aImpaye);
    return resultat;
}

std::int64_t Suivi::totalImpayesFcfa() const noexcept
{
    std::int64_t total = 0;
    for (const auto& loyer : loyers_) {
        total += loyer.resteAPayerFcfa();
    }
    return total;
}

} // namespace uin::residences
