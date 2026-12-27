#include "uincampus/residences/dates.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <chrono>

namespace uin::residences {

namespace {

[[nodiscard]] bool versEntier(std::string_view texte, int& valeur)
{
    if (texte.empty() || !std::ranges::all_of(texte, [](char c) {
            return std::isdigit(static_cast<unsigned char>(c));
        })) {
        return false;
    }
    const auto [position, code] =
        std::from_chars(texte.data(), texte.data() + texte.size(), valeur);
    return code == std::errc{} && position == texte.data() + texte.size();
}

} // namespace

bool dateValide(std::string_view texte)
{
    int annee{};
    int mois{};
    int jour{};
    if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-' ||
        !versEntier(texte.substr(0, 4), annee) || !versEntier(texte.substr(5, 2), mois) ||
        !versEntier(texte.substr(8, 2), jour)) {
        return false;
    }
    const std::chrono::year_month_day date{std::chrono::year{annee},
                                           std::chrono::month{static_cast<unsigned>(mois)},
                                           std::chrono::day{static_cast<unsigned>(jour)}};
    return date.ok();
}

bool moisValide(std::string_view texte)
{
    int annee{};
    int mois{};
    if (texte.size() != 7 || texte[4] != '-' || !versEntier(texte.substr(0, 4), annee) ||
        !versEntier(texte.substr(5, 2), mois)) {
        return false;
    }
    return std::chrono::year_month{std::chrono::year{annee},
                                   std::chrono::month{static_cast<unsigned>(mois)}}
        .ok();
}

} // namespace uin::residences
