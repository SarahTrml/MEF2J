#include "crash_tech.h"

int decouper_ligne_csv(const char *ligne, LigneAccident *donnees) {
    /* Decoupe la ligne aux points-virgules et remplit les 9 champs */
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

    /* Retourne 1 si les 9 colonnes ont bien ete lues, sinon 0 */
    if (nb_lus == 9) {
        return 1;
    }
    return 0;
}