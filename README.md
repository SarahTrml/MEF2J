MEF2J - Crash Tech

Analyse des accidents de la route en France (2005-2024) en langage C.

Binome :
- Sarah Trml
- Ranya Boutih

Format CSV :
Fichier separe par ';' (1 ligne d'en-tete ignoree, 9 colonnes par victime) :
annee;id_accident;id_vehicule;emplacement;type_usager;gravite;genre;annee_naissance;motif_trajet

Compilation :
make

make clean

Execution :
./crashTech <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>

Exemples :
./crashTech YEAR_DATA data/cy_crash_tech_big_shuffled.csv
./crashTech AGE_DATA data/cy_crash_tech_big_shuffled.csv
./crashTech CRASH_DATA data/cy_crash_tech_big_shuffled.csv

Modes :
- YEAR_DATA : accidents uniques et repartition par gravite par annee (2005-2024).
- AGE_DATA : repartition par age en pourcentage avec filtres type et genre.
- CRASH_DATA : recherche d'un accident par annee et collision_id (ex: 00000001).