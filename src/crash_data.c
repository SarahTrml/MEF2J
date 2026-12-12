#include "crash_tech.h"

// hauteur d'un noeud
static int hauteur_noeud(NoeudAccident *n) {
    return (n == NULL) ? 0 : n->hauteur;
}

// plus grand des deux entiers
static int max_deux(int a, int b) {
    return (a > b) ? a : b;
}

// recalcule hauteur d'un noeud a partir de ses fils
static void maj_hauteur(NoeudAccident *n) {
    n->hauteur = 1 + max_deux(hauteur_noeud(n->gauche), hauteur_noeud(n->droit));
}

// rotation simple a droite pour reequilibrer l'AVL
static NoeudAccident *rotation_droite(NoeudAccident *y) {
    NoeudAccident *x = y->gauche;
    NoeudAccident *milieu = x->droit;

    x->droit = y;
    y->gauche = milieu;

    // y passe sous x donc y a jour en premier
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

// rotation simple a gauche pour reequilibrer l'AVL
static NoeudAccident *rotation_gauche(NoeudAccident *x) {
    NoeudAccident *y = x->droit;
    NoeudAccident *milieu = y->gauche;

    y->gauche = x;
    x->droit = milieu;

    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

// ajoute le vehicule + victime dans le noeud accident
static void ajouter_victime_accident(NoeudAccident *acc, const LigneAccident *d) {
    MaillonVehicule *veh = acc->vehicules;
    while (veh != NULL && strcmp(veh->id_vehicule, d->id_vehicule) != 0) {
        veh = veh->suivant;
    }

    if (veh == NULL) {
        veh = malloc(sizeof(MaillonVehicule));
        if (veh == NULL) {
            perror("Erreur malloc vehicule");
            exit(EXIT_FAILURE);
        }
        strcpy(veh->id_vehicule, d->id_vehicule);
        veh->motif_trajet = (short)d->motif_trajet;
        veh->victimes = NULL;
        veh->suivant = acc->vehicules;
        acc->vehicules = veh;
    } else if (veh->motif_trajet <= 0 && d->motif_trajet > 0) {
        veh->motif_trajet = (short)d->motif_trajet;
    }

    MaillonVictime *vic = malloc(sizeof(MaillonVictime));
    if (vic == NULL) {
        perror("Erreur malloc victime");
        exit(EXIT_FAILURE);
    }
    vic->type_usager = (unsigned char)d->type_usager;
    vic->genre = (unsigned char)d->genre;
    if (d->annee_naissance > 0 && d->annee >= d->annee_naissance && (d->annee - d->annee_naissance) <= 120) {
        vic->age = (short)(d->annee - d->annee_naissance);
    } else {
        vic->age = -1;
    }
    vic->gravite = (unsigned char)d->gravite;
    vic->suivant = veh->victimes;
    veh->victimes = vic;
}

// insere un accident dans l'AVL et equilibre l'arbre 
static NoeudAccident *inserer_avl(NoeudAccident *racine, const char *cle, const LigneAccident *d) {
    if (racine == NULL) {
        NoeudAccident *nouveau = malloc(sizeof(NoeudAccident));
        if (nouveau == NULL) {
            perror("Erreur malloc noeud AVL");
            exit(EXIT_FAILURE);
        }
        strcpy(nouveau->cle, cle);
        nouveau->hauteur = 1;
        nouveau->vehicules = NULL;
        nouveau->gauche = NULL;
        nouveau->droit = NULL;
        ajouter_victime_accident(nouveau, d);
        return nouveau;
    }

    int cmp = strcmp(cle, racine->cle);
    if (cmp < 0) {
        racine->gauche = inserer_avl(racine->gauche, cle, d);
    } else if (cmp > 0) {
        racine->droit = inserer_avl(racine->droit, cle, d);
    } else {
        ajouter_victime_accident(racine, d);
        return racine;
    }

    maj_hauteur(racine);
    int equilibre = hauteur_noeud(racine->gauche) - hauteur_noeud(racine->droit);

    if (equilibre > 1 && strcmp(cle, racine->gauche->cle) < 0) {
        return rotation_droite(racine);
    }
    if (equilibre < -1 && strcmp(cle, racine->droit->cle) > 0) {
        return rotation_gauche(racine);
    }
    if (equilibre > 1 && strcmp(cle, racine->gauche->cle) > 0) {
        racine->gauche = rotation_gauche(racine->gauche);
        return rotation_droite(racine);
    }
    if (equilibre < -1 && strcmp(cle, racine->droit->cle) < 0) {
        racine->droit = rotation_droite(racine->droit);
        return rotation_gauche(racine);
    }
    return racine;
}

// cherche un noeud dans l'AVL a partir de sa cle 
static NoeudAccident *chercher_avl(NoeudAccident *racine, const char *cle) {
    while (racine != NULL) {
        int cmp = strcmp(cle, racine->cle);
        if (cmp == 0) {
            return racine;
        }
        racine = (cmp < 0) ? racine->gauche : racine->droit;
    }
    return NULL;
}

// convertit le code du motif de trajet en txt
static const char *texte_motif(int code) {
    if (code == 1) return "Domicile - travail";
    if (code == 2) return "Domicile - ecole";
    if (code == 3) return "Courses";
    if (code == 4) return "Deplacement professionnel";
    if (code == 5) return "Loisirs";
    if (code >= 6) return "Autre";
    return "Non renseigne";
}

// convertit le code du type d'usager en txt
static const char *texte_type(int code) {
    if (code == 1) return "Conducteur";
    if (code == 2) return "Passager";
    if (code == 3) return "Pieton";
    return "Inconnu";
}

// convertit le code du genre en txt
static const char *texte_genre(int code) {
    if (code == 1) return "Homme";
    if (code == 2) return "Femme";
    return "Non releve";
}

// convertit le code de gravite en txt
static const char *texte_gravite(int code) {
    if (code == 1) return "Indemne";
    if (code == 2) return "Tue";
    if (code == 3) return "Blesse grave";
    if (code == 4) return "Blesse leger";
    return "Inconnue";
}

// affiche tous les vehicules + victimes d'un acc
static void afficher_accident(NoeudAccident *acc) {
    printf("\n        Accident %s        \n", acc->cle);
    printf("        ____________________        \n\n");
    for (MaillonVehicule *v = acc->vehicules; v != NULL; v = v->suivant) {
        printf("  Vehicule %s - Trajet : %s\n", v->id_vehicule, texte_motif(v->motif_trajet));
        for (MaillonVictime *vic = v->victimes; vic != NULL; vic = vic->suivant) {
            if (vic->age >= 0) {
                printf("    %s, %s, %d ans, %s\n",
                       texte_type(vic->type_usager),
                       texte_genre(vic->genre),
                       vic->age,
                       texte_gravite(vic->gravite));
            } else {
                printf("    %s, %s, age inconnu, %s\n",
                       texte_type(vic->type_usager),
                       texte_genre(vic->genre),
                       texte_gravite(vic->gravite));
            }
        }
        putchar('\n');
    }
}

// libere tout l'arbre AVL + les listes de vehicules et de victimes
static void liberer_avl(NoeudAccident *racine) {
    if (racine == NULL) {
        return;
    }
    liberer_avl(racine->gauche);
    liberer_avl(racine->droit);

    MaillonVehicule *v = racine->vehicules;
    while (v != NULL) {
        MaillonVictime *vic = v->victimes;
        while (vic != NULL) {
            MaillonVictime *vic_suiv = vic->suivant;
            free(vic);
            vic = vic_suiv;
        }
        MaillonVehicule *v_suiv = v->suivant;
        free(v);
        v = v_suiv;
    }
    free(racine);
}

// construit l'AVL depuis le CSV et permet de rechercher des accidents
void executer_mode_crash(FILE *fichier) {
    char ligne[TAILLE_MAX_LIGNE];
    char cle[24];
    LigneAccident d;
    NoeudAccident *racine = NULL;

    while (fgets(ligne, TAILLE_MAX_LIGNE, fichier) != NULL) {
        if (decouper_ligne_csv(ligne, &d)) {
            if (d.annee < ANNEE_DEBUT || d.annee > ANNEE_FIN) {
                continue;
            }
            snprintf(cle, sizeof(cle), "%d%s", d.annee, d.id_accident);
            racine = inserer_avl(racine, cle, &d);
        }
    }

    int continuer = 1;
    while (continuer == 1) {
        int annee = 0;
        char id_acc[16];

        if (!lire_entier("\nAnnee (2005-2024) : ", ANNEE_DEBUT, ANNEE_FIN, &annee)) {
            break;
        }
        if (!lire_texte("collision_id (ex: 00000001) : ", id_acc, sizeof(id_acc))) {
            break;
        }

        snprintf(cle, sizeof(cle), "%d%s", annee, id_acc);
        NoeudAccident *trouve = chercher_avl(racine, cle);
        if (trouve == NULL) {
            printf("Aucun accident trouve pour %d / %s.\n", annee, id_acc);
        } else {
            afficher_accident(trouve);
        }

        if (!lire_entier("\nAutre recherche ? (1 = oui, 0 = non) : ", 0, 1, &continuer)) {
            break;
        }
    }

    liberer_avl(racine);
}
