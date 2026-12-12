#include "crash_tech.h"

// Range une victime dans la liste chainee triee par age croissant
// Retourne toujours l'adresse du tout premier wagon (tete)
MaillonAge *ajouter_victime_age(MaillonAge *tete, int age, int type_usager, int genre) {
    // Securite : on ignore les lignes ou le type (1..3) ou le genre (1..2) est inconnu
    if (type_usager < 1 || type_usager > 3 || genre < 1 || genre > 2) {
        return tete;
    }

    // CAS 1 : Le train est vide OU cet age est plus petit que le tout premier wagon
    if (tete == NULL || age < tete->age) {
        // calloc reserve un nouveau wagon ET met tout compteurs[4][3] a 0 d'office
        MaillonAge *nouveau = calloc(1, sizeof(MaillonAge));
        if (nouveau == NULL) {
            fprintf(stderr, "Erreur : memoire insuffisante.\n");
            exit(EXIT_FAILURE);
        }
        nouveau->age = age;
        nouveau->compteurs[type_usager][genre] = 1;
        nouveau->suivant = tete; // On accroche l'ancien train derriere lui
        return nouveau;          // Il devient la nouvelle tete du train
    }

    // On avance de wagon en wagon tant que le wagon D'APRES a un age plus petit ou egal
    MaillonAge *courant = tete;
    while (courant->suivant != NULL && courant->suivant->age <= age) {
        courant = courant->suivant;
    }

    // CAS 2 : Le wagon de cet age existe deja ! On ajoute juste +1 dans sa case
    if (courant->age == age) {
        courant->compteurs[type_usager][genre]++;
        return tete;
    }

    // CAS 3 : L'age n'existe pas encore, on cree un wagon juste apres 'courant'
    MaillonAge *nouveau = calloc(1, sizeof(MaillonAge));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante.\n");
        exit(EXIT_FAILURE);
    }
    nouveau->age = age;
    nouveau->compteurs[type_usager][genre] = 1;

    // Ordre vital : on accroche d'abord la suite du train au nouveau wagon,
    // puis on accroche 'courant' au nouveau wagon
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    return tete;
} 
// Renvoie le nb de victimes d'un maillon selon les filtres (0 = tout prendre)
int compter_victimes_maillon(MaillonAge *m, int filtre_type, int filtre_genre) {
    int total = 0;

    for (int t = 1; t <= 3; t++) {
        for (int g = 1; g <= 2; g++) {
            // On additionne si pas de filtre (0) OU si la case correspond au filtre
            if ((filtre_type == 0 || filtre_type == t) &&
                (filtre_genre == 0 || filtre_genre == g)) {
                total += m->compteurs[t][g];
            }
        }
    }
    return total;
}
void afficher_pyramide_ages(MaillonAge *tete, int filtre_type, int filtre_genre) {
    long total = 0;

    // 1er parcours : total global pr calculer les %
    for (MaillonAge *c = tete; c != NULL; c = c->suivant) {
        total += compter_victimes_maillon(c, filtre_type, filtre_genre);
    }

    if (total == 0) {
        printf("\nAucune victime pour ces filtres.\n");
        return;
    }

    printf("\n--- Pyramide des ages (total : %ld) ---\n", total);

    // 2e parcours : affichage du % et d'une barre visuelle par age
    for (MaillonAge *c = tete; c != NULL; c = c->suivant) {
        int nb = compter_victimes_maillon(c, filtre_type, filtre_genre);
        if (nb == 0) {
            continue;
        }

        double pct = ((double)nb / total) * 100.0;
        int nb_dieses = (int)(pct * 2.0); // 1 '#' par tranche de 0.5 %

        printf("%3d ans : %5.2f %% | ", c->age, pct);
        for (int i = 0; i < nb_dieses; i++) {
            putchar('#');
        }
        putchar('\n');
    }
}

// Libere tous les maillons de la liste chainee
void liberer_liste_ages(MaillonAge *tete) {
    MaillonAge *courant = tete;
    while (courant != NULL) {
        MaillonAge *suivant = courant->suivant; // Sauvegarde avant free
        free(courant);
        courant = suivant;
    }
}

// Point d'entree du mode AGE_DATA
void executer_mode_age(FILE *fichier) {
    char ligne[512];
    LigneAccident d;
    MaillonAge *tete = NULL;

    // Lecture du CSV et remplissage de la liste triee
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (decouper_ligne_csv(ligne, &d)) {
            int age = d.annee - d.annee_naissance;
            if (age >= 0 && age <= 120) {
                tete = ajouter_victime_age(tete, age, d.type_usager, d.genre);
            }
        }
    }

    // Menu interactif
    int choix = -1;
    while (choix != 0) {
        int f_type = 0;
        int f_genre = 0;

        printf("\n--- Menu AGE_DATA ---\n");
        printf("1. Filtrer par type d'usager\n");
        printf("2. Filtrer par genre\n");
        printf("3. Filtrer par type ET genre\n");
        printf("4. Tout afficher (sans filtre)\n");
        printf("0. Quitter\n");
        printf("Choix : ");
        if (scanf("%d", &choix) != 1) {
            break;
        }

        if (choix == 0) {
            break;
        }
        if (choix == 1 || choix == 3) {
            printf("Type (1=Conducteur, 2=Passager, 3=Pieton) : ");
            scanf("%d", &f_type);
        }
        if (choix == 2 || choix == 3) {
            printf("Genre (1=Homme, 2=Femme) : ");
            scanf("%d", &f_genre);
        }

        afficher_pyramide_ages(tete, f_type, f_genre);
    }

    liberer_liste_ages(tete);
}
