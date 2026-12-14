#ifndef CONFIG_H
#define CONFIG_H

#include "cards.h"

typedef enum {
    SPEED_X1,
    SPEED_X2,
    SPEED_SKIP
} BattleSpeed;

typedef struct {
    int height;
    int width;
    float volume;

    BattleSpeed speed_battle;
    float border_mult[BORDER_NB];

    int packs_per_hour;
    int max_packs;

} Config;

void config_default(Config *c);
int ini_parse_line(const char *line, char *key, char *value);
void trim(char *s);
int config_load(Config *c, const char *path);
int config_save(const Config *c, const char *path);

#endif