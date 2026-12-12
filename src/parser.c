#include "crash_tech.h"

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
