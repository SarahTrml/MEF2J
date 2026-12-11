#include "crash_tech.h"

// Range une victime dans la liste chainee triee par age croissant
// Retourne toujours l'adresse du tout premier wagon (tete)
MaillonAge *ajouter_victime_age(MaillonAge *tete, int age, int type_usager, int genre) {
    // Securite : on ignore les lignes ou le type (1..3) ou le genre (1..2) est inconnu
    if (type_usager < 1 || type_usager > 3 || genre < 1 || genre > 2) {
        return tete;
    }

    // CAS 1 : Le train est vide OU cet age est plus petit que le tout premier wagon
    // Exemple : 15 ans arrive alors que la tete est 18 ans -> 15 ans passe tout devant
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