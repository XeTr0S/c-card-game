#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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
    return (int)(pow(p->level,1.5) * 100);
}

int player_add_xp(Player *p, int amount){
    int level_reach = 0;

    if (amount < 0){
        printf("Erreur : la valeur d'xp ajouter ne peut pas être négatif.\n");
        return 0;
    }

    p->xp += amount;

    while (p->xp >= player_xp_to_next(p)){
        int seuil = player_xp_to_next(p);
        
        p->xp -= seuil; 
        p->level += 1;
        level_reach += 1;
    }

    return level_reach;
}

int player_spend(Player *p, int amount){
    if (amount < 0){
        printf("Erreur : la valeur de dépense ne peut pas être négatif.\n");
        return 0;  
    } else if (amount > p->currency){
        printf("Erreur : vous ne pouvez pas dépensez plus que votre argent !\n");
        return 0;  
    }

    p->currency -= amount;
    return 1;
}