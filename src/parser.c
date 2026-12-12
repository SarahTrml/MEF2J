#include <errno.h>
#include "crash_tech.h"

static void vider_tampon(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int decouper_ligne_csv(const char *ligne, LigneAccident *donnees) {
    int nb_lus = sscanf(ligne, "%d;%15[^;];%15[^;];%d;%d;%d;%d;%d;%d",
                        &donnees->annee,
                        donnees->id_accident,
                        donnees->id_vehicule,
                        &donnees->emplacement,
                        &donnees->type_usager,
                        &donnees->gravite,
                        &donnees->genre,
                        &donnees->annee_naissance,
                        &donnees->motif_trajet);

    return (nb_lus == 9);
}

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
