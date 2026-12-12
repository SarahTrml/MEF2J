# MEF2J - Projet Crash Tech

Analyse des accidents de la route en France (2005-2024) en C.

## Compilation

make
make clean

## Execution

./crashTech <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>

- `YEAR_DATA` : nombre d'accidents uniques et repartition par gravite pour une annee (tableau statique de 20 cases).
- `AGE_DATA` : pyramide des ages en pourcentage avec filtres par type d'usager et genre (liste chainee triee).
- `CRASH_DATA` : recherche d'un accident par annee et `collision_id` (AVL avec listes chainees de vehicules et victimes).
