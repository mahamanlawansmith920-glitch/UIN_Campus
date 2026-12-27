#include "uincampus/residences/Csv.hpp"
#include "uincampus/residences/ErreursResidence.hpp"

#include <format>
#include <fstream>
#include <string_view>
#include <system_error>
#include <utility>

namespace uin::residences {

namespace {

constexpr char separateur{';'};
constexpr std::string_view marqueBom{"\xEF\xBB\xBF"};

[[nodiscard]] std::string message(const std::filesystem::path& chemin, std::size_t numero,
                                  std::string_view cause)
{
    return std::format("{} : ligne {} : {}", chemin.string(), numero, cause);
}

[[nodiscard]] std::string proteger(const std::string& champ)
{
    if (champ.find_first_of(";\"\r\n") == std::string::npos) {
        return champ;
    }
    std::string resultat{'"'};
    for (const char c : champ) {
        if (c == '"') {
            resultat += '"';
        }
        resultat += c;
    }
    resultat += '"';
    return resultat;
}

[[nodiscard]] std::string joindre(const std::vector<std::string>& champs)
{
    std::string ligne;
    for (std::size_t i{0}; i < champs.size(); ++i) {
        if (i > 0) {
            ligne += separateur;
        }
        ligne += proteger(champs[i]);
    }
    return ligne;
}

[[nodiscard]] std::vector<std::string>
decouper(std::string_view ligne, const std::filesystem::path& chemin, std::size_t numero)
{
    std::vector<std::string> champs;
    std::string courant;
    bool entreGuillemets{false};

    for (std::size_t i{0}; i < ligne.size(); ++i) {
        const char c{ligne[i]};
        if (entreGuillemets) {
            if (c != '"') {
                courant += c;
            } else if (i + 1 < ligne.size() && ligne[i + 1] == '"') {
                courant += '"';
                ++i;
            } else {
                entreGuillemets = false;
            }
        } else if (c == '"') {
            entreGuillemets = true;
        } else if (c == separateur) {
            champs.push_back(std::move(courant));
            courant.clear();
        } else {
            courant += c;
        }
    }

    if (entreGuillemets) {
        throw FormatInvalide{message(chemin, numero, "guillemet non fermé")};
    }
    champs.push_back(std::move(courant));
    return champs;
}

} // namespace

std::vector<LigneCsv> lireCsv(const std::filesystem::path& chemin,
                              const std::vector<std::string>& enteteAttendu)
{
    std::ifstream fichier{chemin};
    if (!fichier) {
        throw ErreurFichier{std::format("{} : impossible d'ouvrir le fichier", chemin.string())};
    }

    std::vector<LigneCsv> lignes;
    std::string ligne;
    std::size_t numero{0};

    while (std::getline(fichier, ligne)) {
        ++numero;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (numero == 1 && ligne.starts_with(marqueBom)) {
            ligne.erase(0, marqueBom.size());
        }
        if (ligne.empty()) {
            throw FormatInvalide{message(chemin, numero, "ligne vide")};
        }

        std::vector<std::string> champs{decouper(ligne, chemin, numero)};

        if (numero == 1) {
            if (champs != enteteAttendu) {
                throw FormatInvalide{
                    message(chemin, numero,
                            std::format("en-tête incorrect (attendu : {} ; trouvé : {})",
                                        joindre(enteteAttendu), joindre(champs)))};
            }
            continue;
        }

        if (champs.size() != enteteAttendu.size()) {
            throw FormatInvalide{message(chemin, numero,
                                         std::format("{} champ(s) trouvé(s), {} attendu(s)",
                                                     champs.size(), enteteAttendu.size()))};
        }
        lignes.push_back(LigneCsv{numero, std::move(champs)});
    }

    if (fichier.bad()) {
        throw ErreurFichier{std::format("{} : erreur de lecture", chemin.string())};
    }
    if (numero == 0) {
        throw FormatInvalide{std::format("{} : fichier vide", chemin.string())};
    }
    return lignes;
}

void ecrireCsv(const std::filesystem::path& chemin, const std::vector<std::string>& entete,
               const std::vector<std::vector<std::string>>& lignes)
{
    const std::filesystem::path temporaire{chemin.string() + ".tmp"};
    std::error_code erreur;

    {
        std::ofstream fichier{temporaire};
        if (!fichier) {
            throw ErreurFichier{
                std::format("{} : impossible d'écrire le fichier", chemin.string())};
        }
        fichier << marqueBom << joindre(entete) << '\n';
        for (const std::vector<std::string>& ligne : lignes) {
            fichier << joindre(ligne) << '\n';
        }
        fichier.close();
        if (!fichier) {
            std::filesystem::remove(temporaire, erreur);
            throw ErreurFichier{std::format("{} : erreur d'écriture", chemin.string())};
        }
    }

    std::filesystem::rename(temporaire, chemin, erreur);
    if (erreur) {
        const std::string cause{erreur.message()};
        std::filesystem::remove(temporaire, erreur);
        throw ErreurFichier{
            std::format("{} : impossible de remplacer le fichier ({})", chemin.string(), cause)};
    }
}

} // namespace uin::residences