# Journal de bord — Projet Résidences universitaires (uin::residences)

Équipe :
- Abdou Dango Oumarou — Responsable de conception
- Garba Nassamou Abdoul Malik — Responsable qualité
- Mahaman Lawan Mahaman Sani — Responsable de livraison

________________________________________________________________________________
## Règles Git

- Une branche courte par tâche, nommée `prenom/sujet` (ex. : `abdou/chambre`).
- Aucune fusion sans relecture par un autre membre.
- La branche `main` compile toujours.

________________________________________________________________________________

07/12/2026
**Travail fait**
- Lecture et comprehension du projet
- Choix du Sujet
- Répartion des Responsabilités entre les membres
**Difficultés**
- Ambiguïté de comprehension du projet par certains membres de l'équipe
**Décisions**
- Relecture et explication vague du projet par les membres qui ont compris et l'IA
**Prochaine étape**
- Finition du socle
------------------------------------------------------------------------

09/12/2026 au 17/12/2026
**Travail fait***
- Finition du fil rouge restant du socle 
- Mise en place de l'environnement de travail en groupe

**Difficultés**
- problèmes avec la prise en main de l'environnement git et github

**Décisions**
- Brève formation sur git et github sur youtube et l'IA

**Prochaine étape**
- Mise en place du squelette du module
__________________________________________________________________________
18/12/2026
**Travail fait***
- Dépôt forké à partir du socle ; compilation du socle vérifiée.
- Module ajouté dans le CMake (modules/residences).
- Règles Git définies (voir la section « Règles Git » ci-dessus)

**Décisions**

- Branche principale toujours compilable ; fusion seulement après relecture.
- Argent en entiers (francs CFA), liens vers les étudiants par matricule.
- Mahaman Lawan Maman Sani signe son identité avec maigari9937

**Prochaine étape**
- Dossier de conception (jalon 1) : périmètre, diagramme, invariants.

------------------------------------------------------------------------------

**Travail fait**
- périmètre,
- diagramme de classe,
- invariants.

**Difficultés**
-Difficulté à délimiter clairement ce qui relève du module `residences` (métier pur : chambres, séjours, loyers) par rapport à l'interface et à la persistance CSV (`Csv.cpp`, `PersistanceCsv.cpp`).
  - Confusion possible entre les données métier internes et le format d'export tableur.
- Écart rapide entre les diagrammes de conception et l'état réel du code après des renommages (ex. en-têtes `ErreursResidence.hpp`) ou des ajouts de fonctions.
-Difficulté à garder une cohérence stricte sur les règles métier (dates de séjour valides et sans chevauchement, capacité de la chambre respectée, montants non négatifs, unicité des identifiants).
**Décisions**
-

**Prochaine étape**
- Cadrage 
---------------------------------------------------------------------------------
21/12/2026 

* **Travail fait :**
  * **Abdou & Garba :** Conception de l'architecture métier du module dans `modules/residences/` : gestion du parc immobilier (`parc.hpp/cpp`, `residence.hpp/cpp`, `batiment.hpp/cpp`, `chambre.hpp/cpp`) et définition des types de base (`montant.hpp/cpp`, `ErreursResidence.hpp`).
  * **Mahaman :** Définition du format d'échange pour les fichiers de données (`chambres.csv`, `demandes.csv`, `loyers.csv`).
* **Difficulté :**
  * Assurer la cohérence des modèles de données entre le cœur métier et la couche de persistance CSV, tout en garantissant la compatibilité d'affichage des accents dans les tableurs en français (Excel/LibreOffice).
* **Décision :**
  * Centraliser les exceptions métier dans un en-tête dédié (`ErreursResidence.hpp`).
  * Adopter le séparateur `;`, l'encodage **UTF-8 avec BOM (`EF BB BF`)** et la gestion des fins de ligne `\r\n` pour tous les fichiers CSV.
* **Prochaine étape :**
  * Implémenter la gestion des demandes, des critères d'attribution et des fonctions de lecture/export CSV.

----------------------------------------------------------------------------

23/12/2026 

* **Travail fait :**
  * **Abdou & Garba :** Implémentation du module d'attribution des chambres (`demande.hpp/cpp`, `registre_demandes.hpp/cpp`, `criteres.hpp/cpp`, `politique.hpp/cpp`, `attributeur.hpp/cpp`).
  * **Mahaman :** Développement de `PersistanceCsv.cpp` et `Csv.cpp` pour la lecture et l'export des données, ajout de la vérification d'écriture (`flush()`) et intégration de `nettoyerSaisie` dans `main.cpp`.
* **Difficulté :**
  * Les espaces et retours à la ligne traînants dans les entrées console faisaient échouer l'ouverture des fichiers CSV lors des premiers tests.
* **Décision :**
  * Systématiser le passage des chemins saisis par l'utilisateur via `nettoyerSaisie` et vérifier systématiquement l'état du flux après écriture (`flush()`).
  * Séparer clairement la logique de tri/priorisation (`politique`, `criteres`) de l'attribution effective (`attributeur`).
* **Prochaine étape :**
  * Ajouter le suivi des séjours et des loyers, puis configurer l'ensemble de la cible dans `CMakeLists.txt`.
--------------------------------------------------------------------------------
24/12/2026
* **Travail fait :**
  * **Abdou & Garba :** Développement de la gestion des séjours et de la facturation (`sejour.hpp/cpp`, `loyer.hpp/cpp`) et mise à jour de la liste des sources dans `CMakeLists.txt`.
  * **Mahaman :** Alignement de `modules/residences/CMakeLists.txt` pour la cible `uincampus_residences` et vérification de la compilation avec les sanitizers activés (`-fsanitize=address,undefined`).
* **Difficulté :**
  * Échecs de compilation liés à la sensibilité à la casse sous Linux (`csv.hpp` introuvable alors que le fichier s'appelle `Csv.hpp`, erreur `No SOURCES given to target`, et décalage sur le nom de l'en-tête des erreurs).
* **Décision :**
  * Respecter strictement la casse exacte des fichiers existants dans `CMakeLists.txt` et dans toutes les directives `#include`.
* **Prochaine étape :**
  * Exécuter le binaire en ligne de commande pour valider les imports et exports sur les trois jeux de données.

--------------------------------------------------------------------------------
 25/12/2026 

* **Travail fait :**
  * **Mahaman :** Tests du menu interactif sur `chambres`, `demandes` et `loyers`. Contrôle des exports dans `/tmp/` (présence du BOM `ef bb bf`, séparateur `;`, et codes retour CLI `0`, `1`, `2`).
  * **Abdou & Garba :** Vérification de la cohérence des montants (`montant.hpp/cpp`), des séjours et des rapports d'impayés.
* **Difficulté :**
  * Erreur « impossible d'écrire » lors du test d'export à cause d'un chemin relatif sans `/` initial (`home/.../tmp/` au lieu de `/tmp/`).
* **Décision :**
  * Utiliser des chemins absolus valides (`/tmp/export_demandes.csv`, `/tmp/export_loyers.csv`) pour tous les tests d'export et vérifier les fichiers produits avec `od` et `head`.
* **Prochaine étape :**
  * Synchroniser la branche `Mahaman/csv` avec `origin/main` pour intégrer les derniers ajouts d'Abdou et Garba.

-------------------------------------------------------------------------------

 26/12/2026
* **Travail fait :**
  * Récupération des nouveautés d'Abdou et Garba depuis `origin/main` (`loyer.hpp/cpp`, `sejour.hpp/cpp`, `verification.cpp`, `CMakeLists.txt`).
  * Mise en évidence du renommage de l'en-tête des erreurs en `ErreursResidence.hpp`.
* **Difficulté :**
  * Multiples erreurs de compilation en cascade dans `chambre.cpp`, `residence.cpp`, `parc.cpp`, `batiment.cpp`, `attributeur.cpp`, `demande.cpp`, `registre_demandes.cpp` et `loyer.hpp`, qui incluaient encore `erreurs.hpp`.
* **Décision :**
  * Aligner les `#include` sur le nom de référence `ErreursResidence.hpp` sans effectuer de *Discard Changes* destructif afin de préserver le travail de chacun.
* **Prochaine étape :**
  * Finaliser et résoudre les conflits de la Pull Request #13 sur GitHub.

---------------------------------------------------------------------------------

 27 décembre 2026 

* **Travail fait :**
  * **Mahaman :** Résolution des conflits de fusion sur GitHub entre `Mahaman/csv` et `main` :
    * `main.cpp` : conservation des deux blocs d'inclusions (`Accept both changes`).
    * `PersistanceCsv.cpp` : intégration de `dates.hpp` depuis `main` (`Accept incoming change`).
    * `Csv.cpp` : finalisation et validation du fichier.
* **Difficulté :**
  * Conflits simultanés sur les directives `#include` entre la branche locale de persistance CSV et les nouveaux fichiers métier fusionnés depuis `main`.
* **Décision :**
  * Valider les trois fichiers comme résolus sur GitHub afin de conserver toutes les dépendances nécessaires (`dates.hpp`, `ErreursResidence.hpp`, `Csv.hpp`) avant le `Commit merge`.
* **Prochaine étape :**
  * Récupérer la branche fusionnée en local, relancer `cmake --build --preset debug` pour confirmer que le build est vert avec tous les fichiers d'Abdou, Garba et Mahaman, puis finaliser la livraison du Jalon 2.