#include "crash_tech.h"

int decouper_ligne_csv(const char *ligne, LigneAccident *donnees) {
    // sscanf lit la chaine 'ligne' et decoupe les 9 colonnes separees par des ';'
    // %15[^;] veut dire : lis max 15 caracteres jusqu'au prochain ';' (evite tout debordement de tableau)
    // On met '&' devant les int pour donner leur adresse memoire, mais pas devant id_accident/id_vehicule car ce sont deja des tableaux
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

    // sscanf renvoie le nombre de colonnes qu'il a reussi a remplir
    // Si nb_lus == 9, toute la ligne est valide et complete -> on renvoie 1
    if (nb_lus == 9) {
        return 1;
    }

    // Sinon (ligne vide a la fin du fichier ou ligne cassee) -> on renvoie 0 pour l'ignorer
    return 0;
}