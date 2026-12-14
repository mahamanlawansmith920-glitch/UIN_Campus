#include "uincampus/uincampus.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

uin::UE saisirUE(int index)
{
    std::println("\nUE {}", index);
    auto code = uin::lireTexteNonVide("  Code : ");
    auto intitule = uin::lireTexteNonVide("  Intitulé : ");
    int credits = uin::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    double coefficient = uin::lireNote("  Coefficient : ");
    return uin::UE{std::move(code), std::move(intitule), credits, coefficient};
}

void afficherReleve(const uin::Etudiant& etudiant)
{
    std::println("\nRelevé — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    for (const auto& res : etudiant.resultats()) {
        std::println("  {} ({}) : {:.2f}", res.ue.code(), res.ue.intitule(), res.note.valeur());
    }
    if (etudiant.aDesResultats()) {
        std::println("  Moyenne : {:.2f} | Mention : {}", uin::arrondir(etudiant.moyenne()),
                     uin::libelle(etudiant.mention()));
    }
}

void afficherClassement(const uin::Promotion& promotion)
{
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    int rang{1};
    for (const uin::Etudiant* e : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang++, e->nomComplet(),
                     uin::arrondir(e->moyenne()), uin::libelle(e->mention()));
    }
}

} // namespace

int main()
{
    try {
        std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());
        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            uin::Etudiant etudiant{{
                .matricule = uin::lireTexteNonVide("  Matricule : "),
                .nom = uin::lireTexteNonVide("  Nom : "),
                .prenom = uin::lireTexteNonVide("  Prénom : "),
            }};

            for (const uin::UE& ue : ues) {
                const double note = uin::lireNote(std::format("  Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uin::Note{note});
            }

            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument& e) {
                std::println(stderr, "  {} — étudiant ignoré", e.what());
            }
        }

        for (const uin::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}