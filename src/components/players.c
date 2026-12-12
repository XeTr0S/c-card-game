#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "players.h"

void player_init(Player *p, const char *name){

    p->name = malloc(strlen(name) + 1);
    if (p->name == NULL) {
        fprintf(stderr, "Erreur : plus de mémoire\n");
        exit(1);
    }

    strcpy(p->name, name);

    p->level = 1;
    p->xp = 0;
    p->currency = 100;
    p->collection_count = 0;
    p->deck_count = 0;
    p->active_deck = -1;

    for (int i = 0; i < UPG_NB; i++){
        p->upgrades[i] = 0;
    }

    p->pack_reserved = 0;
    p->last_login = time(NULL);
}

void player_free(Player *p){
    free(p->name);
    p->name = NULL;
}

int player_xp_to_next(const Player *p){
    return p->level * 100;
}