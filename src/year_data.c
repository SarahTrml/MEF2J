#include "crash_tech.h"

void executer_mode_annee(FILE *fichier) {
    StatsAnnee stats[NB_ANNEES] = {0};

    for (int i = 0; i < NB_ANNEES; i++) {
        stats[i].accidents_vus = calloc(MAX_ID_ACCIDENT, sizeof(unsigned char));
        if (stats[i].accidents_vus == NULL) {
            fprintf(stderr, "Erreur allocation memoire.\n");
            exit(EXIT_FAILURE);
        }
    }

    char ligne[TAILLE_MAX_LIGNE];
    LigneAccident donnees;

    while (fgets(ligne, TAILLE_MAX_LIGNE, fichier) != NULL) {
        if (!decouper_ligne_csv(ligne, &donnees)) {
            continue;
        }
        if (donnees.annee < ANNEE_DEBUT || donnees.annee > ANNEE_FIN) {
            continue;
        }

        int idx = donnees.annee - ANNEE_DEBUT;
        int num_acc = atoi(donnees.id_accident);

        // un meme accident revient sur plusieurs lignes (1 ligne = 1 victime)
        if (num_acc > 0 && num_acc < MAX_ID_ACCIDENT && stats[idx].accidents_vus[num_acc] == 0) {
            stats[idx].accidents_vus[num_acc] = 1;
            stats[idx].total_accidents++;
        }

        if (donnees.gravite == 1) {
            stats[idx].indemnes++;
        } else if (donnees.gravite == 2) {
            stats[idx].tues++;
        } else if (donnees.gravite == 3) {
            stats[idx].blesses_graves++;
        } else if (donnees.gravite == 4) {
            stats[idx].blesses_legers++;
        }
    }

    int annee_choisie = -1;
    while (annee_choisie != 0) {
        printf("\nAnnee (2005-2024, 0 pour quitter) : ");
        if (scanf("%d", &annee_choisie) != 1) {
            break;
        }

        if (annee_choisie == 0) {
            break;
        }
        if (annee_choisie >= ANNEE_DEBUT && annee_choisie <= ANNEE_FIN) {
            int idx = annee_choisie - ANNEE_DEBUT;
            printf("\nAnnee %d\n", annee_choisie);
            printf("Accidents      : %d\n", stats[idx].total_accidents);
            printf("Indemnes       : %d\n", stats[idx].indemnes);
            printf("Tues           : %d\n", stats[idx].tues);
            printf("Blesses graves : %d\n", stats[idx].blesses_graves);
            printf("Blesses legers : %d\n", stats[idx].blesses_legers);
        } else {
            printf("Annee hors bornes (2005 a 2024).\n");
        }
    }

    for (int i = 0; i < NB_ANNEES; i++) {
        free(stats[i].accidents_vus);
    }
}
