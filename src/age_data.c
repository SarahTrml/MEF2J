#include "crash_tech.h"

// ajoute une victime au bon age dans la liste chainee triee
MaillonAge *ajouter_victime_age(MaillonAge *tete, int age, int type_usager, int genre) {
    int t = (type_usager >= 1 && type_usager <= 3) ? type_usager : 0;
    int g = (genre >= 1 && genre <= 2) ? genre : 0;

    // Si liste vide ou age plus petit
    if (tete == NULL || age < tete->age) {
        MaillonAge *nouveau = calloc(1, sizeof(MaillonAge));
        if (nouveau == NULL) {
            fprintf(stderr, "Erreur allocation memoire.\n");
            exit(EXIT_FAILURE);
        }
        nouveau->age = age;
        nouveau->compteurs[t][g] = 1;
        nouveau->suivant = tete;
        return nouveau;
    }

    MaillonAge *courant = tete;
    while (courant->suivant != NULL && courant->suivant->age <= age) {
        courant = courant->suivant;
    }

    if (courant->age == age) {
        courant->compteurs[t][g]++;
        return tete;
    }

    MaillonAge *nouveau = calloc(1, sizeof(MaillonAge));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur allocation memoire.\n");
        exit(EXIT_FAILURE);
    }
    nouveau->age = age;
    nouveau->compteurs[t][g] = 1;
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
    return tete;
}

// compte le nombre de victimes d'un age avec les filtres choisis
int compter_victimes_maillon(MaillonAge *m, int filtre_type, int filtre_genre) {
    int total = 0;

    for (int t = 0; t <= 3; t++) {
        for (int g = 0; g <= 2; g++) {
            if ((filtre_type == 0 || filtre_type == t) &&
                (filtre_genre == 0 || filtre_genre == g)) {
                total += m->compteurs[t][g];
            }
        }
    }
    return total;
}

// affiche la pyramide des ages en % avec des #
void afficher_pyramide_ages(MaillonAge *tete, int filtre_type, int filtre_genre) {
    long total = 0;
    for (MaillonAge *c = tete; c != NULL; c = c->suivant) {
        total += compter_victimes_maillon(c, filtre_type, filtre_genre);
    }

    if (total == 0) {
        printf("\nAucune victime pour ces filtres.\n");
        return;
    }

    printf("\n       Pyramide des ages (total : %ld)       \n", total);
    printf("       _________________________________       \n\n");
    for (MaillonAge *c = tete; c != NULL; c = c->suivant) {
        int nb = compter_victimes_maillon(c, filtre_type, filtre_genre);
        if (nb == 0) {
            continue;
        }

        double pct = ((double)nb / total) * 100.0;
        int nb_dieses = (int)(pct * 2.0);

        printf("  %3d ans : %5.2f %% ", c->age, pct);
        for (int i = 0; i < nb_dieses; i++) {
            putchar('#');
        }
        putchar('\n');
    }
}

// libere toute la liste chainee des ages
void liberer_liste_ages(MaillonAge *tete) {
    MaillonAge *courant = tete;
    while (courant != NULL) {
        MaillonAge *suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}

// lit le CSV + remplit la liste des ages + lance le menu AGE_DATA
void executer_mode_age(FILE *fichier) {
    char ligne[TAILLE_MAX_LIGNE];
    LigneAccident d;
    MaillonAge *tete = NULL;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (decouper_ligne_csv(ligne, &d)) {
            if (d.annee < ANNEE_DEBUT || d.annee > ANNEE_FIN || d.annee_naissance <= 0) {
                continue;
            }
            int age = d.annee - d.annee_naissance;
            if (age >= 0 && age <= 120) {
                tete = ajouter_victime_age(tete, age, d.type_usager, d.genre);
            }
        }
    }

    int choix = -1;
    while (choix != 0) {
        int f_type = 0;
        int f_genre = 0;

        printf("\n        Menu AGE_DATA        \n");
        printf("        _____________        \n\n");
        printf("  1. Filtrer par type d'usager\n");
        printf("  2. Filtrer par genre\n");
        printf("  3. Filtrer par type et genre\n");
        printf("  4. Tout afficher\n");
        printf("  0. Quitter\n\n");

        if (!lire_entier("Choix : ", 0, 4, &choix) || choix == 0) {
            break;
        }

        if (choix == 1 || choix == 3) {
            if (!lire_entier("Type (1=Conducteur, 2=Passager, 3=Pieton) : ", 1, 3, &f_type)) {
                break;
            }
        }
        if (choix == 2 || choix == 3) {
            if (!lire_entier("Genre (1=Homme, 2=Femme) : ", 1, 2, &f_genre)) {
                break;
            }
        }

        afficher_pyramide_ages(tete, f_type, f_genre);
    }

    liberer_liste_ages(tete);
}
