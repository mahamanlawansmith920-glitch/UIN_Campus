#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace uin::residences {

/// Rôle : une ligne de données d'un fichier CSV, avec son numéro dans le fichier.
/// Invariant : le numéro est au moins 2 (la ligne 1 est l'en-tête) et le nombre de champs
/// est le même que dans l'en-tête.
struct LigneCsv {
    std::size_t numero;
    std::vector<std::string> champs;
};

[[nodiscard]] std::vector<LigneCsv> lireCsv(const std::filesystem::path& chemin,
                                            const std::vector<std::string>& enteteAttendu);

void ecrireCsv(const std::filesystem::path& chemin, const std::vector<std::string>& entete,
               const std::vector<std::vector<std::string>>& lignes);

} // namespace uin::residences