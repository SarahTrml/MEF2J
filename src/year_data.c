#include "crash_tech.h"

// Gere tout le mode YEAR_DATA :
// 1. Cree un tableau de 20 cases (une case par annee de 2005 a 2024)
// 2. Lit le CSV ligne par ligne et remplit les stats de chaque annee sans compter 2 fois un meme accident
// 3. Ouvre un menu en boucle pour afficher l'annee demandee par l'utilisateur
// 4. Libere la memoire dynamique (free) avant de quitter
void executer_mode_annee(FILE *fichier) {

    // Tableau statique de 20 structures StatsAnnee, toutes initialisees a 0 grace a {0}
    StatsAnnee stats[NB_ANNEES] = {0}; 

    // Pour chacune des 20 annees, on alloue un tableau marqueur de 100 000 cases
    for (int i = 0; i < NB_ANNEES; i++) {
        // calloc reserve la memoire ET met toutes les cases a 0 d'office (0 = accident pas encore vu)
        stats[i].accidents_vus = calloc(MAX_ID_ACCIDENT, sizeof(unsigned char)); 
        if (stats[i].accidents_vus == NULL) {
            fprintf(stderr, "Erreur : memoire insuffisante.\n"); 
            exit(EXIT_FAILURE);
        }
    }

    // Buffer qui recoit le texte brut de chaque ligne lue + structure qui recoit les 9 valeurs decoupees
    char ligne[TAILLE_MAX_LIGNE];
    LigneAccident donnees;

    // On lit le fichier ligne par ligne jusqu'a atteindre la fin (fgets renvoie NULL a la fin)
    while (fgets(ligne, TAILLE_MAX_LIGNE, fichier) != NULL) {

        // On decoupe la ligne aux ';' : si ca renvoie 1, les 9 champs de 'donnees' sont bien remplis
        if (decouper_ligne_csv(ligne, &donnees) == 1) {
            
            // Securite : on verifie que l'annee est bien comprise entre 2005 et 2024
            if (donnees.annee >= ANNEE_DEBUT && donnees.annee <= ANNEE_FIN) {

                // Calcul de l'indice dans le tableau stats : 2005 -> case 0, 2006 -> case 1, ..., 2024 -> case 19
                int indice = donnees.annee - ANNEE_DEBUT; 

                // id_accident est en texte ("00000012"), atoi le convertit en vrai entier (12)
                int num_accident = atoi(donnees.id_accident); 

                // Plusieurs victimes peuvent appartenir au meme accident :
                // On verifie que num_accident ne sort pas du tableau ET que sa case vaut encore 0 (jamais vu)
                if (num_accident > 0 && num_accident < MAX_ID_ACCIDENT && stats[indice].accidents_vus[num_accident] == 0) { 
                    // On marque cet accident a 1 pour ne plus le recompter sur les prochaines victimes
                    stats[indice].accidents_vus[num_accident] = 1; 
                    stats[indice].total_accidents++; 
                }

                // Par contre, chaque ligne est une victime differente, donc on incremente toujours sa gravite
                if (donnees.gravite == 1) {
                    stats[indice].indemnes++;
                } else if (donnees.gravite == 2) {
                    stats[indice].tues++;
                } else if (donnees.gravite == 3) {
                    stats[indice].blesses_graves++;
                } else if (donnees.gravite == 4) {
                    stats[indice].blesses_legers++;
                }
            }
        }
    }

    // Menu interactif : on initialise a -1 pour etre sur d'entrer dans la boucle while
    int annee_choisie = -1;
    while (annee_choisie != 0) {
        printf("\nEntrez une annee entre 2005 et 2024 (ou 0 pour quitter) : ");
        scanf("%d", &annee_choisie);

        if (annee_choisie == 0) {
            printf("Fermeture du mode YEAR_DATA.\n");
        } else if (annee_choisie >= ANNEE_DEBUT && annee_choisie <= ANNEE_FIN) {
            // On recalcule l'indice de l'annee demandee pour afficher ses compteurs
            int indice = annee_choisie - ANNEE_DEBUT;
            printf("\n--- Statistiques %d ---\n", annee_choisie);
            printf("Nombre total d'accidents : %d\n", stats[indice].total_accidents);
            printf("Indemnes (1)             : %d\n", stats[indice].indemnes);
            printf("Tues (2)                 : %d\n", stats[indice].tues);
            printf("Blesses graves (3)       : %d\n", stats[indice].blesses_graves);
            printf("Blesses legers (4)       : %d\n", stats[indice].blesses_legers);
        } else {
            printf("Annee invalide (2005 a 2024 uniquement).\n");
        }
    }

    // Nettoyage obligatoire : on rend chacun des 20 tableaux alloues avec calloc pour eviter toute fuite memoire
    for (int i = 0; i < NB_ANNEES; i++) {
        free(stats[i].accidents_vus);
    }
}