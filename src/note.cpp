#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"

#include <format>
#include <ostream>
#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_{valeur}
{
    if (valeur_ < noteMin || valeur_ > noteMax) {
        throw std::out_of_range(std::format("Note invalide : {} (attendu entre {:.1f} et {:.1f})",
                                            valeur_, noteMin, noteMax));
    }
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