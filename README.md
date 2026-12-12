# Projet Crash Tech - MEF2J

## Présentation

Ce projet a été réalisé en langage C dans le cadre du dépôt `MEF2J`. Il s'agit d'un programme en ligne de commande d'analyse statistique et de recherche sur les accidents corporels de la route en France (2005-2024) à partir d'un fichier CSV.

**Équipe (Binôme) :**
- Sarah
- Ranya

## Principe du programme

Le programme lit un fichier CSV séparé par `;` (dont la première ligne d'en-tête est ignorée) et contenant 9 colonnes par victime (`TAILLE_MAX_LIGNE` = `256`) :

1. `annee` : année de l'accident (`2005` à `2024`).
2. `id_accident` : identifiant de la collision (`char[16]`, zéros en tête conservés).
3. `id_vehicule` : identifiant du véhicule (`char[16]`, lettres acceptées).
4. `emplacement`, `type_usager`, `gravite`, `genre`, `annee_naissance` et `motif_trajet`.

**Attention aux doublons de lignes :** Un même accident apparaît sur plusieurs lignes du fichier (une ligne par victime). Dans `YEAR_DATA`, un tableau marqueur `accidents_vus` (taille `MAX_ID_ACCIDENT` = `100000`) garantit que chaque accident n'est compté qu'une seule fois par année !

## Fonctionnalités implémentées

Conformément au cahier des charges, notre projet intègre :
- **Architecture modulaire** : Le code est découpé en plusieurs fichiers `.c` et `.h` (`crash_tech.h`, `main.c`, `parser.c`, `year_data.c`, `age_data.c`, `crash_data.c`).
- **Sécurité** : Vérification des arguments (`argc == 3`), contrôle d'ouverture du fichier CSV, découpage borné (`%15[^;]`) et validation des saisies utilisateur.
- **Mode `YEAR_DATA`** : Tableau statique de 20 années (`2005` à `2024`) affichant le nombre d'accidents uniques et le détail par gravité.
- **Mode `AGE_DATA`** : Liste chaînée triée par âge croissant avec filtres par type d'usager et genre, et affichage en pourcentage.
- **Mode `CRASH_DATA`** : Arbre AVL équilibré avec listes chaînées imbriquées de véhicules et de victimes pour rechercher un accident précis.
- **Gestion mémoire** : Libération complète de la mémoire dynamique à la fin de chaque mode.

## Compilation

Un `Makefile` est fourni pour simplifier la compilation du projet sous un environnement Linux/Unix. Ouvrez un terminal dans le dossier du projet et exécutez la commande :

    make

*(Note : Si vous ne disposez pas de l'outil `make`, vous pouvez compiler manuellement avec la commande `gcc -Wall -Wextra -g -Iinclude src/*.c -o crashTech`)*

## Exécution

Une fois le programme compilé, lancez-le en tapant dans le terminal avec le mode souhaité et le fichier CSV :

    ./crashTech YEAR_DATA data/cy_crash_tech_big_shuffled.csv
    ./crashTech AGE_DATA data/cy_crash_tech_big_shuffled.csv
    ./crashTech CRASH_DATA data/cy_crash_tech_big_shuffled.csv
```[cite: 4]

```bash
git add README.md && git commit -m "README format final" && git push