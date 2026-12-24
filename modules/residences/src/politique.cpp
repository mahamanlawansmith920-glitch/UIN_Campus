#include "uincampus/residences/politique.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin::residences {

std::vector<Demande*> PolitiqueAttribution::classer(std::vector<Demande*> demandes) const
{
    // Chaque score est calculé une seule fois, puis la comparaison est un ordre total :
    // le matricule, unique, départage toutes les égalités.
    struct Classee {
        double score;
        Demande* demande;
    };
    std::vector<Classee> classees;
    classees.reserve(demandes.size());
    for (Demande* demande : demandes) {
        classees.push_back({score(*demande), demande});
    }

    std::ranges::sort(classees, [](const Classee& a, const Classee& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.demande->date() != b.demande->date()) {
            return a.demande->date() < b.demande->date();
        }
        return a.demande->matricule() < b.demande->matricule();
    });

    std::ranges::transform(classees, demandes.begin(), &Classee::demande);
    return demandes;
}

double PolitiqueDistance::calculerScore(const Demande& demande) const
{
    return demande.criteres().distanceKm();
}

double PolitiqueSociale::calculerScore(const Demande& demande) const
{
    return demande.criteres().niveauSocial();
}

PolitiqueMixte::PolitiqueMixte(double poidsDistance, double poidsSocial, double poidsMerite)
    : poidsDistance_{poidsDistance}, poidsSocial_{poidsSocial}, poidsMerite_{poidsMerite}
{
    const bool positifs = poidsDistance_ >= 0.0 && poidsSocial_ >= 0.0 && poidsMerite_ >= 0.0;
    if (!positifs || poidsDistance_ + poidsSocial_ + poidsMerite_ <= 0.0) {
        throw std::invalid_argument(
            "PolitiqueMixte : les poids doivent être positifs, et au moins un non nul");
    }
}

double PolitiqueMixte::calculerScore(const Demande& demande) const
{
    const Criteres& c = demande.criteres();
    const double distance = std::min(c.distanceKm() / distanceReferenceKm, 1.0);
    const double social = c.niveauSocial() / static_cast<double>(Criteres::niveauSocialMax);
    const double merite = c.moyenne() / Criteres::moyenneMax;
    return poidsDistance_ * distance + poidsSocial_ * social + poidsMerite_ * merite;
}

} // namespace uin::residences
