#include "crash_tech.h"

int main(int argc, char *argv[]) {
    /* 1. Verifier qu'il y a bien 3 arguments */
    if (argc != 3) {
        fprintf(stderr, "Erreur : nombre d'arguments invalide.\n");
        fprintf(stderr, "Usage : %s <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *mode = argv[1];
    char *nom_fichier = argv[2];

    /* 2. Verifier que le mode demande existe */
    if (strcmp(mode, "YEAR_DATA") != 0 &&
        strcmp(mode, "AGE_DATA") != 0 &&
        strcmp(mode, "CRASH_DATA") != 0) {
        fprintf(stderr, "Erreur : mode '%s' inconnu.\n", mode);
        return EXIT_FAILURE;
    }

    /* 3. Ouvrir le fichier CSV en lecture */
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        return EXIT_FAILURE;
    }

    /* 4. Lire et ignorer la 1ere ligne (les titres des colonnes) */
    char ligne[TAILLE_MAX_LIGNE];
    if (fgets(ligne, TAILLE_MAX_LIGNE, fichier) == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV est vide.\n");
        fclose(fichier);
        return EXIT_FAILURE;
    }

    /* 5. Tester la lecture des 3 premieres lignes */
    LigneAccident donnees;
    int nb_lignes = 0;

    while (fgets(ligne, TAILLE_MAX_LIGNE, fichier) != NULL) {
        if (decouper_ligne_csv(ligne, &donnees) == 1) {
            nb_lignes++;
            if (nb_lignes <= 3) {
                printf("Ligne %d -> Annee: %d | Accident: %s | Vehicule: %s | Gravite: %d | Naissance: %d\n",
                       nb_lignes, donnees.annee, donnees.id_accident, donnees.id_vehicule, donnees.gravite, donnees.annee_naissance);
            }
        }
    }

    printf("Total de lignes valides lues : %d\n", nb_lignes);

    /* 6. Fermer le fichier et quitter proprement */
    fclose(fichier);
    return EXIT_SUCCESS;
}