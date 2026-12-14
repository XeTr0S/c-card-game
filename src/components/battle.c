#include <stdio.h>
#include "battle.h"

int battle_card_take_damage(BattleCard *c, int dmg){
    c->hp -= dmg;
    if (c->hp < 0) {
        c->hp = 0;
    }
    return c->hp == 0;
}

int side_next_alive(BattleSide *s) {
    while (s->active < DECK_SIZE && s->cards[s->active].hp == 0) {
        s->active += 1;                                              
    }
    return s->active < DECK_SIZE;
}

int battle_step(Battle *b){
    BattleSide *att = &b->sides[b->current];
    BattleSide *def = &b->sides[1 - b->current];
    BattleCard *a = &att->cards[att->active];
    BattleCard *d = &def->cards[def->active];

    b->turn += 1;
    int mort = battle_card_take_damage(d, a->atk);

    printf("Tour %d : %s (%d ATK) attaque %s -> %d/%d PV\n",
           b->turn, a->name, a->atk, d->name, d->hp, d->max_hp);

    if (mort) {
        printf("%s est K.O. !\n", d->name);
        if (!side_next_alive(def)) {
            return b->current;
        }
        printf("%s entre en combat.\n", def->cards[def->active].name);
    }

    b->current = 1 - b->current;
    return -1;
}

int battle_run(Battle *b){
    int winner = -1;

    while (winner == -1 && b->turn < 500) {
        winner = battle_step(b);
    }
    
    return winner;
}