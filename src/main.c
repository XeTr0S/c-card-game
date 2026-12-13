#include <stdio.h>
#include <stdlib.h>
#include <assert.h> 
#include <string.h>
#include <time.h>

#include "players.h"

static void test_player_init(){
    Player p;

    time_t avant = time(NULL);
    player_init(&p, "Seoo");
    time_t apres = time(NULL);

    assert(strcmp(p.name, "Seoo") == 0);
    assert(p.level == 1);
    assert(p.xp == 0);
    assert(p.currency == 100);
    assert(p.collection_count == 0);
    assert(p.deck_count == 0);
    assert(p.active_deck == -1);

    for (int i = 0; i < UPG_NB; i++){
        assert(p.upgrades[i] == 0);
    }

    assert(p.pack_reserved == 0);
    assert(p.last_login >= avant && p.last_login <= apres);

    player_free(&p);
    assert(p.name == NULL);

    printf("test_player_init : OK\n");
}

static void test_player_xp_to_next(){
    Player p;
    player_init(&p, "Seoo");

    assert(player_xp_to_next(&p) == 100);
    p.level = 5;
    assert(player_xp_to_next(&p) == 1118);

    player_free(&p);
    printf("test_player_xp_to_next : OK\n");
}

static void test_player_add_xp(){
    Player p;
    Player p2;
    player_init(&p, "Seoo");
    player_init(&p2, "Yoyo");

    assert(player_add_xp(&p, 5000) == 6);
    assert(p.level == 7);
    assert(p.xp == 712);

    assert(player_add_xp(&p2, 250) == 1);
    assert(p2.level == 2);
    assert(p2.xp == 150);

    player_free(&p);
    player_free(&p2);
    printf("test_player_add_xp : OK\n");
}

static void test_player_spend(){
    Player p;
    player_init(&p, "Seoo");

    assert(player_spend(&p, 30) == 1);
    assert(p.currency == 70);
    assert(player_spend(&p, 100) == 0);
    assert(p.currency == 70);
    assert(player_spend(&p, 70) == 1);
    assert(p.currency == 0);
    assert(player_spend(&p, -10) == 0);
    assert(p.currency == 0);

    player_free(&p);
    printf("test_player_spend : OK\n");
}

int main(){
    test_player_init();
    test_player_xp_to_next();
    test_player_add_xp();
    test_player_spend();

    printf("Tous les tests passent.\n");
    return 0;
}