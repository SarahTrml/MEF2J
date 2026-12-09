#ifndef CRASH_TECH_H
#define CRASH_TECH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Taille maximale d'une ligne lue dans le fichier CSV */
#define TAILLE_MAX_LIGNE 256

/* Bornes des annees presentes dans les donnees (20 ans au total) */
#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define NB_ANNEES 20

/* Nombre max d'accidents possibles sur une meme annee (sert pour le tableau marqueur) */
#define MAX_ID_ACCIDENT 100000

/* Contient les 9 informations d'une seule ligne du CSV (une victime) */
typedef struct {
    int annee;
    char id_accident[16];   /* Garde en texte car il y a des zeros devant (ex: 00000001) */
    char id_vehicule[16];   /* Garde en texte car il peut y avoir des lettres (ex: A01) */
    int emplacement;
    int type_usager;
    int gravite;            /* 1 = indemne, 2 = tue, 3 = blesse grave, 4 = blesse leger */
    int genre;
    int annee_naissance;
    int motif_trajet;
} LigneAccident;

/* Contient tous les compteurs d'une seule annee pour le mode YEAR_DATA */
typedef struct {
    int total_accidents;          /* Compte chaque accident une seule fois */
    int indemnes;
    int tues;
    int blesses_graves;
    int blesses_legers;
    unsigned char *accidents_vus; /* Tableau de 0 et de 1 : passe a 1 des qu'un accident est deja compte */
} StatsAnnee;

/* Fonctions partagees entre les fichiers .c */
int decouper_ligne_csv(const char *ligne, LigneAccident *donnees);
// const veut dire que la fonction a le droit de lire ce texte mais pas de le modifier
void executer_mode_annee(FILE *fichier);

#endif