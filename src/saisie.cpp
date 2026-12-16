#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp" *

#include <charconv>
#include <iostream>
#include <print>
#include <string>
#include <string_view>

namespace uin {

namespace {

struct EntierLu {
    bool valide{false};
    int valeur{0};
};

struct ReelLu {
    bool valide{false};
    double valeur{0.0};
};

std::string trim(std::string_view texte)
{
    const auto debut = texte.find_first_not_of(" \t\r\n");
    if (debut == std::string_view::npos) {
        return {};
    }
    const auto fin = texte.find_last_not_of(" \t\r\n");
    return std::string{texte.substr(debut, fin - debut + 1)};
}

EntierLu analyserEntier(std::string_view texte)
{
    const std::string nettoye = trim(texte);
    if (nettoye.empty()) {
        return {};
    }
    int valeur{0};
    const char* debut = nettoye.data();
    const char* fin = debut + nettoye.size();
    const auto [ptr, ec] = std::from_chars(debut, fin, valeur);
    if (ec != std::errc{} || ptr != fin) {
        return {};
    }
    return EntierLu{.valide = true, .valeur = valeur};
}

ReelLu analyserReel(std::string_view texte)
{
    std::string nettoye = trim(texte);
    if (nettoye.empty()) {
        return {};
    }
    for (char& c : nettoye) {
        if (c == ',') {
            c = '.';
        }
    }
    double valeur{0.0};
    const char* debut = nettoye.data();
    const char* fin = debut + nettoye.size();
    const auto [ptr, ec] = std::from_chars(debut, fin, valeur);
    if (ec != std::errc{} || ptr != fin) {
        return {};
    }
    return ReelLu{.valide = true, .valeur = valeur};
}

} // namespace

std::string lireTexte(std::string_view invite)
{
    std::print("{}", invite);
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        return {};
    }
    return trim(ligne);
}

std::string lireTexteNonVide(std::string_view invite)
{
    while (true) {
        std::string texte = lireTexte(invite);
        if (!texte.empty()) {
            return texte;
        }
        std::println("    Saisie obligatoire : veuillez entrer un texte non vide.");
    }
}

int lireEntier(std::string_view invite, int min, int max)
{
    while (true) {
        const std::string ligne = lireTexte(invite);
        const EntierLu lu = analyserEntier(ligne);
        if (!lu.valide) {
            std::println("    Entrée invalide : veuillez saisir un entier.");
            continue;
        }
        if (lu.valeur < min || lu.valeur > max) {
            std::println("    Valeur hors limites : saisir un entier entre {} et {}.", min, max);
            continue;
        }
        return lu.valeur;
    }
}
double lireNote(std::string_view invite)
{
    while (true) {
        const std::string ligne = lireTexte(invite);
        const ReelLu lu = analyserReel(ligne);
        if (!lu.valide) {
            std::println("    Entrée invalide : veuillez saisir un nombre.");
            continue;
        }
        if (lu.valeur < noteMin || lu.valeur > noteMax) {
            std::println("    Note invalide : saisir une valeur entre {:.1f} et {:.1f}.", noteMin,
                         noteMax);
            continue;
        }
        return lu.valeur;
    }
}

} // namespace uin