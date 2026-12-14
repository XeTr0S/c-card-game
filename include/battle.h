#ifndef BATTLE_H
#define BATTLE_H

#include "decks.h"

typedef struct {
    char name[32];
    int atk;
    int hp;
    int max_hp;
} BattleCard;

typedef struct {
    BattleCard cards[DECK_SIZE];
    int active;
} BattleSide;

typedef struct {
    BattleSide sides[2];
    int current;
    int turn;
} Battle;

int  battle_card_take_damage(BattleCard *c, int dmg);
int  side_next_alive(BattleSide *s);
int  battle_step(Battle *b);
int  battle_run(Battle *b);

#endif