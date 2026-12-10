#include "crash_tech.h"

int main(int argc, char *argv[]) {
    // Etape 1 : verifier qu'on a bien 3 arguments en ligne de commande :
    // argv[0] = ./crashTech | argv[1] = le mode | argv[2] = le chemin du CSV
    if (argc != 3) {
        fprintf(stderr, "Erreur : nombre d'arguments invalide.\n");
        fprintf(stderr, "Usage : %s <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // On range les arguments dans des pointeurs avec des noms clairs
    char *mode = argv[1];
    char *nom_fichier = argv[2];

    // Etape 2 : ouvrir le fichier CSV en lecture seule ("r")
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        // perror affiche notre texte + la vraie raison systeme (ex: fichier introuvable)
        perror("Erreur lors de l'ouverture du fichier");
        return EXIT_FAILURE;
    }

    // Etape 3 : lire la toute premiere ligne (year;collision_id;...) juste pour la sauter
    // Comme ca, quand on entrera dans le mode choisi, le curseur sera direct sur la 1ere vraie donnee
    char ligne[TAILLE_MAX_LIGNE];
    if (fgets(ligne, TAILLE_MAX_LIGNE, fichier) == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV est vide.\n");
        fclose(fichier);
        return EXIT_FAILURE;
    }

    // Etape 4 : comparer argv[1] avec strcmp (renvoie 0 si les deux mots sont identiques)
    if (strcmp(mode, "YEAR_DATA") == 0) {
        executer_mode_annee(fichier);
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        printf("Mode AGE_DATA pas encore code.\n");
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        printf("Mode CRASH_DATA pas encore code.\n");
    } else {
        fprintf(stderr, "Erreur : mode '%s' inconnu.\n", mode);
        fclose(fichier);
        return EXIT_FAILURE;
    }

    // Etape 5 : toujours refermer le fichier avant de quitter le programme
    fclose(fichier);
    return EXIT_SUCCESS;
}