Rapport final — Module Résidences universitaires (UIN-Campus, sujet 6)

Université Islamique du Niger — Programmation orientée objet en C++ moderne — Projet intégrateur, année 2026-2027

**Équipe :** Abdou Dango Oumarou (conception), Garba Nassamou Abdoul Malik (qualité), Mahaman Lawan Maman Sani (livraison)

Version de travail préparée avec l'aide d'un assistant conversationnel (voir l'annexe B). Chaque membre doit relire, corriger et compléter les passages marqués avant la remise. Les chiffres et les noms de fichiers ci-dessous ont été relevés dans le dépôt de l'équipe.

1. Introduction

L'université attribue des chambres en résidence selon des critères sociaux et académiques, suit les entrées et les sorties des étudiants, et encaisse des loyers mensuels. Ce module étend UIN-Campus pour gérer ces opérations, au niveau de base du cahier des charges.

Périmètre réalisé (exigences RSD-01 à RSD-05) :

- RSD-01 : résidences, bâtiments et chambres (simples ou doubles, avec leur état).
- RSD-02 et RSD-03 : demandes de logement avec leurs critères, classement par une politique d'attribution configurable, attribution des chambres.
- RSD-04 : entrées, sorties et états des lieux (classe `Sejour`). Le suivi complet (`Suivi`) et le raccordement final au menu interactif restent à confirmer selon l'état de fusion de la branche de livraison 
- RSD-05 : loyers mensuels en francs CFA entiers et impayés (classes `Montant` et `Loyer`, rapport des impayés).
- Exigences communes : lecture, écriture et export CSV, menu en mode texte, rapports à l'écran.

Le module utilise les types du socle (notamment `uin::Matricule` et `uin::ErreurUIN`) et ne modifie aucun de ses fichiers.

2. Analyse

Acteurs:Le gestionnaire des résidences est le seul utilisateur de l'application console. L'étudiant n'interagit pas directement : il est désigné par son matricule.

Cas d'utilisation principaux.

1. Charger les chambres, les demandes et les loyers depuis des fichiers CSV.
2. Classer les demandes et attribuer les chambres disponibles.
3. Enregistrer une entrée, puis une sortie avec l'état des lieux.
4. Suivre les paiements et lister les impayés.
5. Afficher les rapports d'occupation et d'impayés, et exporter les données vers un tableur.

Règles métier principales:

- Une chambre simple loge au plus une personne, une chambre double au plus deux ; une chambre hors service n'a aucun occupant.
- À score égal, les demandes sont départagées de façon déterministe : la date de la demande d'abord, puis le matricule.
- Quand une double est à moitié occupée, elle est proposée avant une chambre vide.
- Un paiement ne peut ni être nul, ni dépasser le reste à payer.
- Un séjour ne peut être clos qu'une fois, avec une date de sortie.
- Toutes les sommes d'argent sont des entiers en francs CFA.

 3. Conception

Le détail (diagramme, tableau des classes et invariants) figure dans `docs/conception.md`. Ce rapport en reprend les choix principaux.

Responsabilités et invariants.

| Classe | Rôle | Invariant principal |
|---|---|---|
| `Montant` | Somme entière en FCFA | jamais négatif |
| `Chambre` | Loger et libérer des occupants | 0 ≤ occupants ≤ capacité, pas de doublon |
| `Batiment`, `Residence`, `Parc` | Regrouper les chambres, chercher une place | codes uniques |
| `Criteres`, `Demande`, `RegistreDemandes` | Décrire et ranger les demandes | une demande attribuée a une chambre ; une demande par matricule |
| `PolitiqueAttribution` | Classe abstraite : score et classement | classement déterministe |
| `Attributeur` | Attribuer les chambres | attribution complète ou rien, sans chambre libre rien ne change |
| `Sejour` | Entrée et sortie d'un étudiant | clôture unique, date de sortie fournie |
| `Loyer` | Dû, paiements, impayés | payé ≤ dû |
| `PersistanceCsv` | Lire, écrire, exporter | un fichier invalide est refusé en entier |

Relations et propriété: Les contenants possèdent leurs contenus (`Parc` contient des `Residence`, qui contiennent des `Batiment`, qui contiennent des `Chambre`, dans des `std::vector`). Il n'y a ni `new`, ni `delete`, ni pointeur brut qui possède un objet : la règle du zéro s'applique. Les liens vers les étudiants passent par le matricule, jamais par une copie, et les chambres sont désignées par leur code. Un identifiant ne devient jamais pendant, contrairement à une référence ou à un pointeur.

Hiérarchie polymorphe:`PolitiqueAttribution` est une classe abstraite à destructeur virtuel ; `PolitiqueDistance`, `PolitiqueSociale` et `PolitiqueMixte` en dérivent. Les fonctions publiques `score()` et `classer()` ne sont pas virtuelles ; seule `calculerScore()` l'est, et elle est privée (idiome NVI). Le départage des égalités est donc écrit une seule fois, et `Attributeur` accepte une nouvelle politique sans changer son code. Le choix d'une hiérarchie plutôt que d'un `std::variant` est motivé par l'ajout probable de nouvelles politiques.

Gestion des erreurs:Une valeur invalide lève `std::invalid_argument`. Une règle métier violée lève `ErreurResidence`, qui dérive de `uin::ErreurUIN` : un seul `catch` suffit à l'application. Une situation attendue comme l'absence de chambre libre est renvoyée par `std::expected` (`Attributeur::attribuerDemande`), et rien n'est modifié. Les opérations qui échouent laissent l'objet intact (garantie forte), par exemple `Loyer::enregistrerPaiement`.

**Persistance.** Le socle sauvegarde ses propres données en JSON mais ne sait pas lire les fichiers du module. `PersistanceCsv` contient donc une seule routine de lecture CSV, utilisée pour tous les fichiers, sans copie de code du socle. Le séparateur est le point-virgule, et les exports commencent par un BOM UTF-8 pour s'ouvrir dans un tableur en français.

4. Réalisation

Organisation du code: Le module est dans `modules/residences/` : les en-têtes dans `include/uincampus/residences/`, l'implémentation dans `src/`, l'application console dans `app/main.cpp` et le programme de vérification dans `tests/verification.cpp`. Le `CMakeLists.txt` du module construit la bibliothèque `uincampus_residences`, l'application `uin-residences` et le programme `uin_residences_verification`.

**Organisation du travail.** Chaque membre a travaillé sur des branches courtes, fusionnées par pull request. Le journal de bord est dans `JOURNAL.md`. Côté qualité (`qualite/verification`), les travaux ont porté sur l'intégration de `Sejour` et `Loyer`, le branchement CMake/CTest de `uin_residences_verification`, la relecture statique et la vérification de non-modification du socle (`[À VÉRIFIER par Mahaman : nombre exact de PR fusionnées et faits marquants du journal]`).

Difficultés rencontrées.

- Sensibilité aux majuscules.Un fichier inclus sous le nom `csv.hpp` alors qu'il s'appelait `Csv.hpp` compilait sous Windows mais pas sous Linux. Corrigé par une pull request qui a réparé la branche principale.
- *Renommage d'un en-tête.* Le passage de `erreurs.hpp` à `ErreursResidence.hpp` a cassé la compilation des fichiers qui incluaient l'ancien nom. Les trois fichiers concernés ont été corrigés.
- Conflit de `CMakeLists.txt`: Deux branches avaient modifié la liste des fichiers du module. Résolu en gardant les lignes des deux côtés.
- Fausses alertes de l'éditeur:L'éditeur (clangd) affichait des erreurs sur des fichiers qui compilent correctement, car il utilisait une version trop ancienne pour lire la bibliothèque standard de GCC 16. Le compilateur reste la référence.

5. Qualité

Programme de vérification: Le programme `tests/verification.cpp` exécute 16 cas, affiche `[OK]` ou `[ECHEC]` pour chacun et renvoie un code de retour non nul en cas d'échec. Ce choix correspond au niveau de base du cahier des charges (ET-30 et ET-31, section 0.4), sans bibliothèque externe de test.

| Domaine | Cas vérifiés |
|---|---|
| `Montant` | un montant négatif est refusé |
| `Loyer` | paiement partiel ; solde exact ; paiement excessif refusé sans rien modifier |
| `Sejour` | sortie enregistrée avec date et état ; double clôture refusée |
| `Chambre` | double à moitié occupée acceptant une personne puis pleine ; sortie puis réattribution de la place |
| `Parc` | une double à moitié occupée est préférée à une chambre vide |
| `Attributeur` | égalité de score départagée de façon déterministe ; plus de chambre libre ; sortie puis réattribution |
| Fichiers CSV | aller-retour des loyers ; aller-retour des chambres ; fichier corrompu refusé ; fichier absent refusé |

Les quatre tests incontournables du sujet 6 y figurent : égalité de score, chambre double à moitié occupée, attribution impossible, sortie puis réattribution. Six cas sont des cas d'erreur, et chacun vérifie que l'erreur est signalée et que l'état n'a pas changé.

Compilation: Le preset `debug` utilise `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` (options du projet) et active AddressSanitizer et UBSan. La compilation complète à neuf (`--clean-first`) se termine sans erreur ni avertissement avec GCC 16.2 sous Debian. Sur l'environnement de test Kali/GCC courant, la bibliothèque `uincampus_residences` et `uin_residences_verification` compilent avec `-Wall -Wextra` (`[À VÉRIFIER : résultats GCC 14 et Clang si testés sur la machine de démonstration]`).

Relecture.Avant chaque fusion, le code a été contrôlé pour les interdits de la section 5.4 : `new` et `delete`, `using namespace` dans un en-tête, macros de constantes, `catch` vide, `printf` et `std::endl`, casts à la C, tableaux C. Le seul résultat trouvé est `= delete` (classe non copiable), qui est autorisé. Cette relecture a aussi permis de détecter, avant la livraison, les erreurs de compilation sous Linux décrites en section 4.

Limites: Les alertes de style de `clang-tidy` (nombres écrits en dur dans les cas de test, noms courts) n'ont pas été traitées : elles relèvent de l'approfondissement. Il n'y a pas de test unitaire GoogleTest ni de mesure de couverture. Les contrôles d'intégrité référentielle avancés (par exemple le rejet d'un matricule inconnu lors d'un import croisé) restent à couvrir si la suite est étendue (`[À VÉRIFIER : ajout d'un cas de référence invalide]`).

6. Bilan

Écarts avec le dossier de conception: La classe `Suivi` prévue dans le dossier de conception n'est pas encore intégrée au périmètre validé de cette version ; le suivi repose sur `Sejour` et `Loyer` (`[À VÉRIFIER : statut final de Suivi]`).

Limites: Fonctionnalités avancées non réalisées : listes d'attente persistantes, gestion des incidents, statistiques multi-semestres ; les options `--aide` et `--version` côté module relèvent de l'approfondissement (le binaire socle `uin-campus` conserve les siennes).

Perspectives:Ajouter une politique d'attribution supplémentaire sans modifier l'`Attributeur`, la liste d'attente avec réattribution automatique à la libération d'une chambre, et un test paramétré avec GoogleTest.

Annexe A — Demandes de modification du socle

Aucun fichier du socle n'a été modifié. Le seul changement hors du dossier du module est la ligne `add_subdirectory(modules/residences)` ajoutée au `CMakeLists.txt` racine, prévue par le cahier des charges (section 6.1).

Annexe B — Déclaration d'usage d'outils d'assistance

| Membre | Outil | Usage | Parties concernées |
|---|---|---|---|
| Garba Nassamou Abdoul Malik | Assistant conversationnel ; `/usr/bin/c++` (preset `debug`) ; CMake / CTest (`build/debug`) ; binaires `uin_residences_verification` et `uin-residences` | Aide à la structure du programme de vérification, écriture des cas de test, relecture statique du code de l'équipe, résolution de problèmes Git/compilation, exécution des tests (`ctest --test-dir build/debug/modules/residences --output-on-failure`) et des exécutables debug (`./build/debug/modules/residences/uin_residences_verification`, `./build/debug/modules/residences/uin-residences`),  | `tests/verification.cpp`, `Loyer`, `Sejour`, `uin-residences`, `README.md`, `docs/rapport.md` |
| Abdou Dango Oumarou | Git / GitHub, éditeur C++, compilateur C++23, documentation docs/conception.md | Conception du domaine, hiérarchie des politiques et `Attributeur` | `attributeur`, `parc`, `politique`, `montant` |
| Mahaman Lawan Maman Sani | VS Code, Git / GitHub, CMake / Ninja, /usr/bin/c++ (preset debug), docs C++23| Intégration CMake, persistance CSV et livraison | `PersistanceCsv`, `CMakeLists.txt`, `JOURNAL.md`,`README.md',rédaction d'une version de travail du README et de ce rapport dans docs/rapport.md` |

Chaque membre reste responsable du code livré et doit pouvoir expliquer et modifier n'importe quelle partie du module lors de la soutenance.

Annexe C — Sources citées

Cahier des charges du projet intégrateur (M. M. S. Boureima), documentation de `nlohmann/json` (bibliothèque du socle), documentation CMake/CTest et références C++23 (`std::expected`, `std::format`, `std::print`).
