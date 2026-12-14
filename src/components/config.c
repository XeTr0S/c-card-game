#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "cards.h"

void config_default(Config *c){
    c->height = 720;
    c->width = 1280;
    c->volume = 0.8;

    c->speed_battle = SPEED_X1;

    float valeurs[BORDER_NB] = {1,2,3,5,10,20};

    for(int i = 0; i<BORDER_NB; i++){
        c->border_mult[i] = valeurs[i];
    }

    c->packs_per_hour = 2;
    c->max_packs = 10;
}

void trim(char *s){
    int i = strlen(s) - 1;
    int cpt = 0;

    while (i >= 0 && isspace(s[i])){
        s[i] = '\0';
        i--; 
    }

    while (isspace(s[cpt])) {
        cpt += 1;
    }

    memmove(s, s+cpt , strlen(s+cpt) + 1);
}

int ini_parse_line(const char *line, char *key, char *value){
    char buf[256];

    strncpy(buf, line, sizeof buf - 1);
    buf[sizeof buf - 1] = '\0';

    trim(buf);

    if (buf[0] == '\0' || buf[0] == '#' || buf[0] == '[' || buf[0] == ';') {
        return 0;
    }

    char *egal = strchr(buf, '=');
    if (egal == NULL){
        return 0;
    }

    *egal = '\0';

    strcpy(key, &buf[0]);
    strcpy(value, egal + 1);

    trim(key);
    trim(value);

    if (key[0] == '\0') {
        return 0;
    }

    return 1;
}

static const char *BORDER_KEYS[BORDER_NB] = {
    "border_none", "border_silver", "border_gold",
    "border_diamond", "border_rainbow", "border_darkness"
};

int config_load(Config *c, const char *path){
    FILE *f = fopen(path, "r");
    if (f == NULL){
        return -1;
    }

    char line[256], key[256], value[256];

    while (fgets(line, sizeof line, f) != NULL){
        if (!ini_parse_line(line, key, value)){
            continue;
        }

        if (strcmp(key, "height") == 0){
            int v = atoi(value);
            if (v > 0) c->height = v;
        }
        else if (strcmp(key, "width") == 0){
            int v = atoi(value);
            if (v > 0) c->width = v;
        }
        else if (strcmp(key, "volume") == 0){
            float v = atof(value);
            if (v >= 0 && v <= 1) c->volume = v;
        } 
        else if (strcmp(key, "speed_battle") == 0){
            int v = atoi(value);
            if (v >= SPEED_X1 && v <= SPEED_SKIP) c->speed_battle = v;
        }
        else if (strcmp(key, "packs_per_hour") == 0) {
            int v = atoi(value);
            if (v > 0) c->packs_per_hour = v;
        }
        else if (strcmp(key, "max_packs") == 0) {
            int v = atoi(value);
            if (v > 0) c->max_packs = v;
        }
        else {
            for (int i = 0; i < BORDER_NB; i++) {
                if (strcmp(key, BORDER_KEYS[i]) == 0) {
                    float v = atof(value);
                    if (v > 0) c->border_mult[i] = v;
                }
            }
        }
    }

    fclose(f);
    return 0;
}

int config_save(const Config *c, const char *path) {
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }

    fprintf(f, "# Configuration de Card Clash\n\n");

    fprintf(f, "[affichage]\n");
    fprintf(f, "width=%d\n", c->width);
    fprintf(f, "height=%d\n", c->height);

    fprintf(f, "\n[audio]\n");
    fprintf(f, "volume=%.2f\n", c->volume);

    fprintf(f, "\n[combat]\n");
    fprintf(f, "# 0 = x1, 1 = x2, 2 = passer\n");
    fprintf(f, "speed_battle=%d\n", c->speed_battle);

    fprintf(f, "\n[bordures]\n");
    for (int i = 0; i < BORDER_NB; i++) {
        fprintf(f, "%s=%.2f\n", BORDER_KEYS[i], c->border_mult[i]);
    }

    fprintf(f, "\n[packs]\n");
    fprintf(f, "packs_per_hour=%d\n", c->packs_per_hour);
    fprintf(f, "max_packs=%d\n", c->max_packs);

    fclose(f);
    return 0;
}