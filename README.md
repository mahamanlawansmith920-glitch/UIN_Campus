# UIN-Campus

Système de gestion académique de l'UIN.

- **Langage :** C++23
- **Système de build :** CMake (v3.25+)
- **Analyse statique et formatage :** `clang-format` et `clang-tidy`
- 
- Un compilateur supportant C++23 (`g++` 13+ ou `clang` 16+)
- `CMake` 3.25 ou supérieur
- `clang-format` et `clang-tidy`
- `Git`

---

## Compilation et Exécution

### 1. Configuration et Build avec CMake Presets

Pour configurer et compiler le projet en mode **Debug** :


# UIN-Campus — Module Résidences universitaires

Module de gestion des résidences universitaires pour UIN-Campus (projet intégrateur, sujet 6). Il attribue les chambres aux étudiants selon une politique configurable, suit les entrées et sorties, et gère les loyers et les impayés en francs CFA. Le module étend le socle UIN-Campus sans le modifier. Les données sont lues et écrites en fichiers CSV.

## Équipe

- Abdou Dango Oumarou — responsable de conception
- Garba Nassamou Abdoul Malik — responsable qualité
- Mahaman Lawan Mahaman Sani — responsable de livraison

-> Prérequis

- CMake 3.25 ou plus, Ninja
- GCC 14 ou plus (le code utilise `std::print`), ou Clang 18 ou plus
- Git
- Accès à Internet pour la première configuration (CMake télécharge la bibliothèque JSON du socle)

-> Construction et tests

```bash
cmake --preset debug
cmake --build build/debug
ctest --test-dir build/debug/modules/residences --output-on-failure
```

Le preset `debug` compile avec `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` et active AddressSanitizer et UBSan. La compilation doit se faire sans aucun avertissement.

Pour lancer directement le programme de vérification :

```bash
./build/debug/modules/residences/uin_residences_verification
```

Il exécute les cas de test et affiche `[OK]` ou `[ECHEC]` pour chacun, puis le total. Le code de retour est `0` si tous les cas passent.

-> Utilisation

```bash
./build/debug/modules/residences/uin-residences
```

L'application affiche un menu en mode texte :

| Choix | Action |
|---|---|
| 1 | Charger les chambres (CSV) |
| 2 | Charger les demandes (CSV) |
| 3 | Charger les loyers (CSV) |
| 4 | Afficher le rapport d'occupation |
| 5 | Afficher le rapport des impayés |
| 6, 7, 8 9,10,11,12,13,14,15,16,17| Exporter les chambres, les demandes, les loyers Charger les séjours (CSV)");
 Exporter les séjours,Ajouter une chambre,Enregistrer une demande,Attribuer les chambres,Enregistrer une entrée,Enregistrer une sortie,Ajouter un loyers,Enregistrer un paiement" (CSV pour tableur) |
| 0 | Quitter |

Codes de retour : `0` succès, `1` fichier invalide ou illisible (le message cite la cause), `2` fin de l'entrée (Ctrl+D).

-> Fichiers CSV

- Séparateur : point-virgule `;`. Les exports commencent par un BOM UTF-8 pour s'ouvrir correctement dans un tableur en français.
- Un fichier invalide est refusé en entier, avec un message indiquant le fichier, la ligne et la cause.
- Les montants sont des entiers en francs CFA.
-   Fichiers 
-> chambres.csv

residence;batiment;code;type;etat;occupants
Residence Nord;A;A101;simple;libre;
Residence Nord;A;A102;double;libre;
Residence Nord;A;A103;simple;hors_service;
Residence Sud;B;B201;double;occupee;UIN-2026-003
-> chambres_invalide.csv

residence;batiment;code;type;etat;occupants
 Residence Nord;A;A101;simple;libre;
Residence Nord;A;A101;double;libre;
-> demandes.csv

matricule;date_demande;distance_km;niveau_social;moyenne;statut;code_chambre
UIN-2026-001;2026-10-01;300;2;12.50;en_attente;
UIN-2026-002;2026-10-02;100;3;14.00;en_attente;
UIN-2026-003;2026-09-15;800;1;15.25;attribuee;B201
-> loyers.csv
matricule;mois;montant_du;montant_paye
UIN-2026-003;2026-10;10000;10000
UIN-2026-003;2026-11;10000;4000
-> sejours.csv
matricule;code_chambre;date_entree;etat_entree;date_sortie;etat_sortie
UIN-2026-004;A101;2025-10-05;Bon;2026-07-20;Moyen
UIN-2026-003;B201;2026-10-01;Bon;;




->  Documentation

- `docs/conception.md` : dossier de conception (périmètre, diagramme de classes, invariants)
- `docs/rapport.md` : rapport final
- `JOURNAL.md` : journal de bord de l'équipe

-> État du projet

- Réalisé : chambres, bâtiments, résidences et parc (RSD-01) ; demandes et politiques d'attribution (RSD-02, RSD-03) ; lecture, écriture et export CSV ; menu et rapports d'occupation et d'impayés ; classes `Loyer` et `Sejour` ; programme de vérification (16 cas).
