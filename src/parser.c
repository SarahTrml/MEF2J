#include <errno.h>
#include "crash_tech.h"

// vide le buffer clavier si la saisie est trop longue
static void vider_tampon(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// recupere une colonne du CSV jusqu'au prochain ';' (meme si elle est vide)
static const char *lire_colonne(const char *p, char *col, size_t max) {
    size_t i = 0;
    while (*p != '\0' && *p != ';' && *p != '\r' && *p != '\n') {
        if (i + 1 < max) {
            col[i++] = *p;
        }
        p++;
    }
    col[i] = '\0';
    return (*p == ';') ? (p + 1) : NULL;
}

// decoupe une ligne du fichier CSV et remplit la structure LigneAccident
int decouper_ligne_csv(const char *ligne, LigneAccident *donnees) {
    char col[9][24];
    const char *p = ligne;

    for (int i = 0; i < 9; i++) {
        if (p == NULL) {
            return 0;
        }
        const char *suiv = lire_colonne(p, col[i], sizeof(col[i]));
        if (i < 8 && suiv == NULL) {
            return 0;
        }
        p = suiv;
    }

    if (col[0][0] == '\0' || col[1][0] == '\0') {
        return 0;
    }

    donnees->annee = atoi(col[0]);
    strncpy(donnees->id_accident, col[1], 15);
    donnees->id_accident[15] = '\0';

    if (col[2][0] == '\0') {
        strcpy(donnees->id_vehicule, "Inconnu");
    } else {
        strncpy(donnees->id_vehicule, col[2], 15);
        donnees->id_vehicule[15] = '\0';
    }

    donnees->emplacement = atoi(col[3]);
    donnees->type_usager = atoi(col[4]);
    donnees->gravite = atoi(col[5]);
    donnees->genre = atoi(col[6]);
    donnees->annee_naissance = (col[7][0] == '\0') ? -1 : atoi(col[7]);
    donnees->motif_trajet = atoi(col[8]);

    return 1;
}

// demande un entier a l'utilisateur entre min et max sans planter sur du texte
int lire_entier(const char *message, int min, int max, int *valeur) {
    char buf[64];

    while (1) {
        printf("%s", message);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            putchar('\n');
            return 0;
        }
        if (strchr(buf, '\n') == NULL) {
            vider_tampon();
            printf("Saisie trop longue (attendu entre %d et %d).\n", min, max);
            continue;
        }

        char *fin = NULL;
        errno = 0;
        long n = strtol(buf, &fin, 10);
        while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n') {
            fin++;
        }

        if (fin == buf || *fin != '\0' || errno == ERANGE || n < min || n > max) {
            printf("Saisie invalide (attendu entre %d et %d).\n", min, max);
            continue;
        }

        *valeur = (int)n;
        return 1;
    }
}

// demande une chaine de caracteres a l'utilisateur (ex: collision_id)
int lire_texte(const char *message, char *dest, size_t taille_dest) {
    char buf[64];

    while (1) {
        printf("%s", message);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            putchar('\n');
            return 0;
        }
        if (strchr(buf, '\n') == NULL) {
            vider_tampon();
            printf("Texte trop long (%zu caracteres max).\n", taille_dest - 1);
            continue;
        }

        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] == '\0' || strlen(buf) >= taille_dest) {
            printf("Saisie invalide (1 a %zu caracteres).\n", taille_dest - 1);
            continue;
        }

        strcpy(dest, buf);
        return 1;
    }
}
