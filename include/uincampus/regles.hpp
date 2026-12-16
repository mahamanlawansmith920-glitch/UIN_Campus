#pragma once
#include "uincampus/regles.hpp"
#include <format>
#include <string_view>

namespace uin {

inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;
inline constexpr double seuilValidation = 10.0;

enum class Mention {
    Ajournement,
    Passable,
    AssezBien,
    Bien,
    TresBien,
};

[[nodiscard]] constexpr Mention mentionPour(double moyenne) noexcept
{
    if (moyenne < seuilValidation) {
        return Mention::Ajournement;
    }
    if (moyenne < 12.0) {
        return Mention::Passable;
    }
    if (moyenne < 14.0) {
        return Mention::AssezBien;
    }
    if (moyenne < 16.0) {
        return Mention::Bien;
    }
    return Mention::TresBien;
}

[[nodiscard]] constexpr std::string_view libelle(Mention mention) noexcept
{
    switch (mention) {
    case Mention::Ajournement:
        return "Ajournement";
    case Mention::Passable:
        return "Passable";
    case Mention::AssezBien:
        return "Assez bien";
    case Mention::Bien:
        return "Bien";
    case Mention::TresBien:
        return "Très bien";
    }
    return "";
}

} // namespace uin

template <> struct std::formatter<uin::Mention> : std::formatter<std::string_view> {
    auto format(uin::Mention mention, std::format_context& ctx) const
    {
        return std::formatter<std::string_view>::format(uin::libelle(mention), ctx);
    }
};