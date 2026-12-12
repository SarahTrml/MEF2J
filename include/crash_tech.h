#ifndef CRASH_TECH_H
#define CRASH_TECH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Taille max du buffer pour lire une ligne du CSV (256 caracteres suffisent largement)
#define TAILLE_MAX_LIGNE 256

// Bornes des annees du sujet : de 2005 a 2024 inclus, ca fait 20 annees pile
#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define NB_ANNEES 20

// Taille du tableau marqueur par annee (dans les gros fichiers les id montent vers 88 000, donc 100 000 passe large)
#define MAX_ID_ACCIDENT 100000

// Structure qui represente UNE ligne du CSV, donc les infos d'une seule victime
typedef struct {
    int annee;
    char id_accident[16];   // En texte (char[]) et pas en int pour garder les zeros au debut (ex: "00000001")
    char id_vehicule[16];   // En texte aussi car il y a des lettres melangees aux chiffres (ex: "A01")
    int emplacement;
    int type_usager;
    int gravite;            // Code gravite : 1 = indemne, 2 = tue, 3 = blesse grave, 4 = blesse leger
    int genre;
    int annee_naissance;
    int motif_trajet;
} LigneAccident;

// Structure qui stocke toutes les stats accumulees pour UNE annee (mode YEAR_DATA)
typedef struct {
    int total_accidents;          // Compteur d'accidents uniques (on ne veut pas compter 2 fois le meme accident)
    int indemnes;
    int tues;
    int blesses_graves;
    int blesses_legers;
    unsigned char *accidents_vus; // Tableau dynamique de 0 et de 1 : case i = 1 si l'accident i a deja ete compte
} StatsAnnee;

// Represente un wagon de la liste chainee pour le mode AGE_DATA (1 maillon = 1 age precis)
typedef struct MaillonAge {
    int age;                    // Age de la victime au moment de l'accident (annee - annee_naissance)
    int compteurs[4][3];        // Mini-tableau 2D : [type_usager (1..3)][genre (1..2)]
    struct MaillonAge *suivant; // Pointeur vers le wagon de l'age suivant (ou NULL si fin de liste)
} MaillonAge;


// Une victime rattachee a un vehicule
typedef struct MaillonVictime {
    unsigned char type_usager;
    unsigned char genre;
    short age;
    unsigned char gravite;
    struct MaillonVictime *suivant;
} MaillonVictime;

// Un vehicule implique dans un accident
typedef struct MaillonVehicule {
    char id_vehicule[16];
    short motif_trajet;
    MaillonVictime *victimes;
    struct MaillonVehicule *suivant;
} MaillonVehicule;

// Un noeud de l'AVL = un accident unique (cle = annee + id_accident)
typedef struct NoeudAccident {
    char cle[24];
    int hauteur;
    MaillonVehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
} NoeudAccident;

// Prototypes des fonctions partagees entre nos fichiers .c
// const devant ligne = la fonction lit la chaine sans avoir le droit de la modifier
int decouper_ligne_csv(const char *ligne, LigneAccident *donnees);
void executer_mode_annee(FILE *fichier);
void executer_mode_age(FILE *fichier);
void executer_mode_crash(FILE *fichier);
#endif