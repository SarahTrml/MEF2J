#ifndef CRASH_TECH_H 
#define CRASH_TECH_H 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 256 
typedef struct {
    int year;
    char collision_id[16];
    char vehicle_id[16];
    int location;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
} CrashRow;

/* Découpe une ligne CSV et remplit la structure CrashRow.
   Renvoie 1 si la ligne est valide, 0 sinon. */
int parse_csv_line(const char *line, CrashRow *row);

#endif 
