#include "crash_tech.h"

int parse_csv_line(const char *line, CrashRow *row) {
    

    int parsed = sscanf(line, "%d;%15[^;];%15[^;];%d;%d;%d;%d;%d;%d",
                        &row->year,
                        row->collision_id,
                        row->vehicle_id,
                        &row->location,
                        &row->user_type,
                        &row->severity,
                        &row->gender,
                        &row->birth_year,
                        &row->purpose);

    if (parsed == 9) {
        return 1;
    }
    return 0;
}