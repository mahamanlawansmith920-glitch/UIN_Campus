# Dossier de conception — Résidences universitaires

Jalon 1 — Sujet 6, UIN, POO en C++ moderne, 2026-2027

## 1. Périmètre

Le module residences (espace de noms uin::residences) réalise les cinq exigences du sujet 6, au niveau de base : sauvegarde en CSV, aucune bibliothèque externe. Il étend le socle sans le modifier : un étudiant y est référencé par son matricule.

| Réf.   | Fonction                                           | Classes                                       |
|--------|----------------------------------------------------|-----------------------------------------------|
| RSD-01 | Résidences, bâtiments, chambres                    | Parc, Residence, Batiment, Chambre            |
| RSD-02 | Demandes de logement et critères                   | Demande, Criteres, RegistreDemandes           |
| RSD-03 | Classement par politique configurable, attribution | PolitiqueAttribution et dérivées, Attributeur |
| RSD-04 | Entrées, sorties, état des lieux                   | Sejour, EtatDesLieux, Suivi                   |
| RSD-05 | Loyers mensuels en FCFA, impayés                   | Montant, Loyer, Suivi                         |

## 2. Diagramme de classes

![Diagramme de classes](media/image1.png)

Losanges pleins : possession. Flèches pointillées : lien par identifiant ou utilisation. Flèche creuse : héritage.

## 3. Classes et invariants

Chaque constructeur garantit les invariants : aucun objet invalide ne peut exister. Une information n’est stockée qu’une fois (la capacité se déduit du type de chambre, le reste à payer du dû et du payé).

| Classe               | Rôle                                                                         | Invariants                                                                                         |
|----------------------|------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------|
| Montant              | Somme entière en FCFA                                                        | Jamais négatif                                                                                     |
| Chambre              | Loger et libérer des occupants                                               | 0 ≤ occupants ≤ capacité ; aucun occupant si hors service ; pas de doublon                         |
| Batiment             | Regrouper des chambres                                                       | Codes de chambre uniques                                                                           |
| Residence            | Regrouper des bâtiments, taux d’occupation                                   | Noms de bâtiment uniques                                                                           |
| Parc                 | Retrouver une chambre, chercher une place (doubles à moitié pleines d’abord) | Codes de chambre uniques dans tout le parc                                                         |
| Criteres             | Distance, niveau social, moyenne                                             | Distance ≥ 0 ; niveau de 0 à 3 ; moyenne de 0 à 20                                                 |
| Demande              | État d’une demande d’un étudiant                                             | Une demande attribuée a toujours une chambre                                                       |
| RegistreDemandes     | Enregistrer et retrouver les demandes                                        | Une seule demande par matricule                                                                    |
| PolitiqueAttribution | Classe abstraite : score et classement                                       | Classement déterministe : score, puis date, puis matricule                                         |
| Attributeur          | Attribuer les chambres selon une politique                                   | Une attribution est faite en entier ou pas du tout ; sans chambre libre, rien ne change            |
| Sejour, EtatDesLieux | Entrée et sortie d’un étudiant, état de la chambre                           | Date de sortie ≥ date d’entrée ; clôture unique                                                    |
| Loyer, Suivi         | Dus, paiements, impayés, entrées et sorties                                  | Payé ≤ dû ; un loyer par étudiant et par mois ; un étudiant ne loge que dans une chambre à la fois |
| PersistanceCsv       | Sauvegarder, charger, exporter                                               | Un fichier invalide est refusé en entier, avec le fichier, la ligne et la cause                    |

## 4. Relations et choix de conception

Aucun new, aucun delete, aucun pointeur brut qui possède : la règle du zéro s’applique.

- **Composition.** Parc contient des Residence, qui contiennent des Batiment, qui contiennent des Chambre, dans des std::vector : le contenant possède ses contenus. Attributeur et Suivi reçoivent le Parc et le RegistreDemandes par référence et ne possèdent pas les données.
- **Liens par identifiant.** Chambre, Demande, Sejour et Loyer désignent un étudiant par son uin::Matricule, le type du socle : le format est déjà validé et on ne peut pas confondre un matricule avec une chaîne quelconque. Une chambre est désignée par son code. Un identifiant ne devient jamais pendant.
- **Stratégie et NVI.** PolitiqueAttribution est une classe abstraite à destructeur virtuel ; PolitiqueDistance, PolitiqueSociale et PolitiqueMixte en dérivent. score() et classer() sont publiques et non virtuelles ; seule calculerScore() est virtuelle et privée, donc le départage des égalités est écrit une seule fois. Attributeur accepte une nouvelle politique sans changer son code.
- **Erreurs.** Une valeur invalide lève std::invalid_argument. Une règle métier violée lève ErreurResidence, qui dérive de uin::ErreurUIN comme le demande ET-18 : un seul catch de uin::ErreurUIN suffit à l’application. Une absence se code par un pointeur nul.
- **Attribution impossible.** Plus de chambre libre est une situation attendue, pas une anomalie : Attributeur::attribuerDemande renvoie un std::expected avec un message clair, et rien ne change (la demande reste en attente, le parc est intact). La campagne complète, Attributeur::attribuer, range ces demandes dans le champ nonServies du rapport.
- **Fichiers CSV.** persistence.hpp du socle sauvegarde les données du socle en JSON : il ne sait pas lire les fichiers du module. PersistanceCsv contient donc une seule lecture de CSV, utilisée par tous les fichiers du module, sans copie de code du socle. Les échecs lèvent FormatInvalide ou ErreurFichier, déjà définies dans le socle.
- **Dates.** std::chrono::year_month_day et std::chrono::year_month, sans classe maison.

## 5. Répartition des rôles

| Rôle                      | Responsabilité                                                              | Membre                      |
|---------------------------|-----------------------------------------------------------------------------|-----------------------------|
| Responsable de conception | Diagramme de classes, cohérence de l’architecture, respect de la règle d’or | Abdou Dango Oumarou         |
| Responsable qualité       | Tests, compilation sans avertissement                                       | Garba Nassamou Abdoul Malik |
| Responsable de livraison  | Planning, branches Git, documentation                                       | Mahaman Lawan Mahaman Sani  |
