#include "crash_tech.h"

// verifie les arguments + ouvre le CSV + lance le bon mode
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *mode = argv[1];
    FILE *fichier = fopen(argv[2], "r");
    if (fichier == NULL) {
        perror("Erreur ouverture CSV");
        return EXIT_FAILURE;
    }

    // on saute la ligne
    char ligne[TAILLE_MAX_LIGNE];
    if (fgets(ligne, TAILLE_MAX_LIGNE, fichier) == NULL) {
        fprintf(stderr, "Erreur : fichier vide.\n");
        fclose(fichier);
        return EXIT_FAILURE;
    }

    if (strcmp(mode, "YEAR_DATA") == 0) {
        executer_mode_annee(fichier);
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        executer_mode_age(fichier);
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        executer_mode_crash(fichier);
    } else {
        fprintf(stderr, "Erreur : mode '%s' inconnu.\n", mode);
        fclose(fichier);
        return EXIT_FAILURE;
    }

    fclose(fichier);
    return EXIT_SUCCESS;
}
