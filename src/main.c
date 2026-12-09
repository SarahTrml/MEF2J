#include "crash_tech.h"

int main(int argc, char *argv[]) {
    /* 1. Vérifier les 3 arguments */
    if (argc != 3) {
        fprintf(stderr, "Erreur : nombre d'arguments invalide.\n");
        fprintf(stderr, "Usage : %s <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *mode = argv[1];
    char *filename = argv[2];

    /* 2. Vérifier le mode */
    if (strcmp(mode, "YEAR_DATA") != 0 &&
        strcmp(mode, "AGE_DATA") != 0 &&
        strcmp(mode, "CRASH_DATA") != 0) {
        fprintf(stderr, "Erreur : mode '%s' inconnu.\n", mode);
        fprintf(stderr, "Modes autorises : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return EXIT_FAILURE;
    }

    /* 3. Ouvrir le fichier CSV */
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        return EXIT_FAILURE;
    }

    /* 4. NOUVEAU : Lire le fichier ligne par ligne */
    char line[MAX_LINE_LEN];
    CrashRow row;
    int line_count = 0;

    /* On lit la 1ère ligne (les titres) juste pour la sauter */
    if (fgets(line, MAX_LINE_LEN, file) == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV est vide.\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    /* On lit toutes les lignes suivantes une par une */
    while (fgets(line, MAX_LINE_LEN, file) != NULL) {
        if (parse_csv_line(line, &row) == 1) {
            line_count++;
            if (line_count <= 3) {
                printf("Ligne %d -> Annee: %d | Accident: %s | Vehicule: %s | Gravite: %d | Naissance: %d\n",
                       line_count, row.year, row.collision_id, row.vehicle_id, row.severity, row.birth_year);
            }
        }
    }

    printf("Total de lignes valides lues : %d\n", line_count);

    fclose(file);
    return EXIT_SUCCESS;
}