#pragma once

#include "uincampus/regles.hpp"
#include <compare>
#include <expected>
#include <format>
#include <iosfwd>
#include <string>

namespace uin {

class Note {
  public:
    /// @throws std::invalid_argument si la valeur est hors de [noteMin; noteMax]
    explicit Note(double valeur);

    /// Version sans exception du constructeur : la note, ou le message d'erreur.
    [[nodiscard]] static std::expected<Note, std::string> essayer(double valeur);

    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const { return valeur_; }
    [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }
    [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }

    friend auto operator<=>(const Note&, const Note&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Note& note);

  private:
    double valeur_;
};

namespace litteraux {

[[nodiscard]] Note operator""_note(long double valeur);
[[nodiscard]] Note operator""_note(unsigned long long valeur);

} // namespace litteraux

} // namespace uin

template <> struct std::formatter<uin::Note> : std::formatter<double> {
    auto format(const uin::Note& note, std::format_context& ctx) const
    {
        return std::formatter<double>::format(note.valeur(), ctx);
    }
};
