#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"

#include <format>
#include <ostream>
#include <stdexcept>
#include <string>

namespace uin {
namespace {

[[nodiscard]] bool estNoteValide(double valeur)
{
    return valeur >= noteMin && valeur <= noteMax;
}

[[nodiscard]] std::string messageNoteInvalide(double valeur)
{
    return std::format("Note invalide : {} (attendu entre {:.1f} et {:.1f})", valeur, noteMin,
                       noteMax);
}

} // namespace

Note::Note(double valeur) : valeur_{valeur}
{
    if (!estNoteValide(valeur_)) {
        throw std::out_of_range(messageNoteInvalide(valeur_));
    }
}

std::expected<Note, std::string> Note::essayer(double valeur)
{
    if (!estNoteValide(valeur)) {
        return std::unexpected(messageNoteInvalide(valeur));
    }
    return Note{valeur};
}

std::ostream& operator<<(std::ostream& flux, const Note& note)
{
    return flux << note.valeur_;
}

namespace litteraux {

Note operator""_note(long double valeur)
{
    return Note{static_cast<double>(valeur)};
}

Note operator""_note(unsigned long long valeur)
{
    return Note{static_cast<double>(valeur)};
}

} // namespace litteraux

} // namespace uin
