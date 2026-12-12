#ifndef CRASH_TECH_H
#define CRASH_TECH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE_MAX_LIGNE 256
#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define NB_ANNEES 20
#define MAX_ID_ACCIDENT 1500000

// structure pour stocker une ligne du CSV
typedef struct {
    int annee;
    char id_accident[16]; 
    char id_vehicule[16];
    int emplacement;
    int type_usager;
    int gravite;       
    int genre;
    int annee_naissance;
    int motif_trajet;
} LigneAccident;

// stat d'une annee pour YEAR_DATA
typedef struct {
    int total_accidents;
    int indemnes;
    int tues;
    int blesses_graves;
    int blesses_legers;
    unsigned char *accidents_vus; // 1 si l'id a deja ete compte cette annee
} StatsAnnee;

// maillon de la liste chainee pour AGE_DATA
typedef struct MaillonAge {
    int age;
    int compteurs[4][3]; // [type_usager][genre]
    struct MaillonAge *suivant;
} MaillonAge;

// structures pour l'AVL et les listes de CRASH_DATA
typedef struct MaillonVictime {
    unsigned char type_usager;
    unsigned char genre;
    short age;
    unsigned char gravite;
    struct MaillonVictime *suivant;
} MaillonVictime;

typedef struct MaillonVehicule {
    char id_vehicule[16];
    short motif_trajet;
    MaillonVictime *victimes;
    struct MaillonVehicule *suivant;
} MaillonVehicule;

typedef struct NoeudAccident {
    char cle[24]; // annee collee a id_accident
    int hauteur;
    MaillonVehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
} NoeudAccident;

void executer_mode_annee(FILE *fichier);
void executer_mode_age(FILE *fichier);
void executer_mode_crash(FILE *fichier);

#include "parser.h"

#endif
