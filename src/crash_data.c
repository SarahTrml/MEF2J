#include "crash_tech.h"

// Renvoie la hauteur d'un noeud (0 si vide pour pas faire de segfault)
static int hauteur_noeud(NoeudAccident *n) {
    if (n == NULL) {
        return 0;
    }
    return n->hauteur;
}

static int max_deux(int a, int b) {
    return (a > b) ? a : b;
}

// Recalcule la hauteur apres une insertion ou une rotation
static void maj_hauteur(NoeudAccident *n) {
    n->hauteur = 1 + max_deux(hauteur_noeud(n->gauche), hauteur_noeud(n->droit));
}

// Rotation droite quand ca penche trop a gauche
static NoeudAccident *rotation_droite(NoeudAccident *y) {
    NoeudAccident *x = y->gauche;
    NoeudAccident *milieu = x->droit; // On garde ce sous-arbre de cote avant de deplacer

    x->droit = y;
    y->gauche = milieu;

    // On met d'abord y a jour parce qu'il est passe en dessous de x
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

// Rotation gauche quand ca penche trop a droite
static NoeudAccident *rotation_gauche(NoeudAccident *x) {
    NoeudAccident *y = x->droit;
    NoeudAccident *milieu = y->gauche;

    y->gauche = x;
    x->droit = milieu;

    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

// Range la victime dans la liste du bon vehicule de l'accident
static void ajouter_victime_accident(NoeudAccident *acc, const LigneAccident *d) {
    MaillonVehicule *veh = acc->vehicules;
    while (veh != NULL && strcmp(veh->id_vehicule, d->id_vehicule) != 0) {
        veh = veh->suivant;
    }

    // Si on voit ce vehicule pour la 1ere fois, on cree son maillon en tete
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

    // Ajout de la victime en tete de la liste du vehicule (pas besoin de trier ici)
    MaillonVictime *vic = malloc(sizeof(MaillonVictime));
    if (vic == NULL) {
        perror("Erreur malloc victime");
        exit(EXIT_FAILURE);
    }
    vic->type_usager = (unsigned char)d->type_usager;
    vic->genre = (unsigned char)d->genre;
    vic->age = (short)(d->annee - d->annee_naissance);
    vic->gravite = (unsigned char)d->gravite;
    vic->suivant = veh->victimes;
    veh->victimes = vic;
}

// Insere la ligne dans l'AVL et reequilibre si la difference depasse 1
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
        // Meme accident deja present : on rajoute juste la ligne dedans
        ajouter_victime_accident(racine, d);
        return racine;
    }

    maj_hauteur(racine);
    int equilibre = hauteur_noeud(racine->gauche) - hauteur_noeud(racine->droit);

    // Les 4 cas de rotation AVL classiques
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

// Recherche classique dans l'arbre avec la cle annee+id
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

// Traduction des codes du CSV en texte pour l'affichage
static const char *texte_motif(int code) {
    if (code == 1) return "Domicile - travail";
    if (code == 2) return "Domicile - ecole";
    if (code == 3) return "Courses";
    if (code == 4) return "Deplacement professionnel";
    if (code == 5) return "Loisirs";
    if (code >= 6) return "Autre";
    return "Non renseigne";
}

static const char *texte_type(int code) {
    if (code == 1) return "Conducteur";
    if (code == 2) return "Passager";
    if (code == 3) return "Pieton";
    return "Inconnu";
}

static const char *texte_genre(int code) {
    if (code == 1) return "Homme";
    if (code == 2) return "Femme";
    return "Non releve";
}

static const char *texte_gravite(int code) {
    if (code == 1) return "Indemne";
    if (code == 2) return "Tue";
    if (code == 3) return "Blesse grave";
    if (code == 4) return "Blesse leger";
    return "Inconnue";
}

// Parcourt les vehicules de l'accident puis les victimes de chaque vehicule
static void afficher_accident(NoeudAccident *acc) {
    printf("\n=== Accident %s ===\n", acc->cle);
    for (MaillonVehicule *v = acc->vehicules; v != NULL; v = v->suivant) {
        printf("Vehicule %s | Trajet : %s\n", v->id_vehicule, texte_motif(v->motif_trajet));
        for (MaillonVictime *vic = v->victimes; vic != NULL; vic = vic->suivant) {
            printf("  - %s | %s | %d ans | Gravite : %s\n",
                   texte_type(vic->type_usager),
                   texte_genre(vic->genre),
                   vic->age,
                   texte_gravite(vic->gravite));
        }
    }
}

// Libere d'abord les fils, puis les listes victimes/vehicules, et enfin le noeud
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
            MaillonVictime *vic_suiv = vic->suivant; // Sauvegarde avant free
            free(vic);
            vic = vic_suiv;
        }
        MaillonVehicule *v_suiv = v->suivant;
        free(v);
        v = v_suiv;
    }
    free(racine);
}

// Point d'entree du mode CRASH_DATA
void executer_mode_crash(FILE *fichier) {
    char ligne[TAILLE_MAX_LIGNE];
    char cle[24];
    LigneAccident d;
    NoeudAccident *racine = NULL;

    // On colle l'annee et collision_id pour avoir une cle unique par accident
    while (fgets(ligne, TAILLE_MAX_LIGNE, fichier) != NULL) {
        if (decouper_ligne_csv(ligne, &d)) {
            snprintf(cle, sizeof(cle), "%d%s", d.annee, d.id_accident);
            racine = inserer_avl(racine, cle, &d);
        }
    }

    int continuer = 1;
    while (continuer == 1) {
        int annee = 0;
        char id_acc[16];

        printf("\nAnnee de l'accident (%d-%d) : ", ANNEE_DEBUT, ANNEE_FIN);
        if (scanf("%d", &annee) != 1) {
            break;
        }
        printf("Identifiant collision_id (ex: 00000001) : ");
        if (scanf("%15s", id_acc) != 1) {
            break;
        }

        snprintf(cle, sizeof(cle), "%d%s", annee, id_acc);
        NoeudAccident *trouve = chercher_avl(racine, cle);
        if (trouve == NULL) {
            printf("Aucun accident trouve pour %d / %s.\n", annee, id_acc);
        } else {
            afficher_accident(trouve);
        }

        printf("\nChercher un autre accident ? (1 = oui, 0 = non) : ");
        if (scanf("%d", &continuer) != 1) {
            break;
        }
    }

    liberer_avl(racine);
}