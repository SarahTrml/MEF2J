#ifndef PARSER_H
#define PARSER_H

#include "crash_tech.h"

// prot des fnct de lecture + decoup CSV
int decouper_ligne_csv(const char *ligne, LigneAccident *donnees);
int lire_entier(const char *message, int min, int max, int *valeur);
int lire_texte(const char *message, char *dest, size_t taille_dest);

#endif
