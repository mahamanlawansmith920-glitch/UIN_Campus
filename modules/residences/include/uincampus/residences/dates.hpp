#pragma once

#include <string_view>

namespace uin::residences {

/// Vrai si le texte est une date réelle au format AAAA-MM-JJ.
[[nodiscard]] bool dateValide(std::string_view texte);

/// Vrai si le texte est un mois réel au format AAAA-MM.
[[nodiscard]] bool moisValide(std::string_view texte);

} // namespace uin::residences
