#include <stdio.h>
#include <stdlib.h>
#include <assert.h> 
#include <string.h>
#include <time.h>

#include "raylib.h"
#include "players.h"
#include "config.h"
#include "battle.h"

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

static void test_ini_parse_line(){
    char key[256], value[256];

    assert(ini_parse_line("volume=0.8\n", key, value) == 1);
    assert(strcmp(key, "volume") == 0);
    assert(strcmp(value, "0.8") == 0);

    assert(ini_parse_line("  width = 1280  \r\n", key, value) == 1);
    assert(strcmp(key, "width") == 0);
    assert(strcmp(value, "1280") == 0);

    assert(ini_parse_line("\n", key, value) == 0);
    assert(ini_parse_line("   \n", key, value) == 0);
    assert(ini_parse_line("# commentaire\n", key, value) == 0);
    assert(ini_parse_line("; commentaire\n", key, value) == 0);
    assert(ini_parse_line("[audio]\n", key, value) == 0);
    assert(ini_parse_line("pas de egal\n", key, value) == 0);
    assert(ini_parse_line("=5\n", key, value) == 0);

    printf("test_ini_parse_line : OK\n");
}

static void test_trim(void) {
    char s1[] = "abc  \n";
    trim(s1);
    assert(strcmp(s1, "abc") == 0);

    char s2[] = "  abc  \r\n";
    trim(s2);
    assert(strcmp(s2, "abc") == 0);

    char s3[] = "   \n";
    trim(s3);
    assert(strcmp(s3, "") == 0);

    char s4[] = " a b ";
    trim(s4);
    assert(strcmp(s4, "a b") == 0);

    printf("test_trim : OK\n");
}

static void test_config_default(){
    Config c;
    config_default(&c);

    assert(c.width == 1280);
    assert(c.height == 720);
    assert(c.volume == 0.8f);
    assert(c.speed_battle == SPEED_X1);

    float attendu[BORDER_NB] = {1, 2, 3, 5, 10, 20};
    for (int i = 0; i < BORDER_NB; i++) {
        assert(c.border_mult[i] == attendu[i]);
    }

    assert(c.packs_per_hour == 2);
    assert(c.max_packs == 10);

    printf("test_config_default : OK\n");
}

static void test_config_load(){
    FILE *f = fopen("test_load.conf", "w");
    assert(f != NULL);
    fprintf(f, "# fichier de test\n");
    fprintf(f, "[affichage]\n");
    fprintf(f, "width = 800\n");
    fprintf(f, "height=-10\n");
    fprintf(f, "volume=0.5\n");
    fprintf(f, "speed_battle=2\n");
    fprintf(f, "border_gold=4.5\n");
    fprintf(f, "packs_per_hour=5\n");
    fprintf(f, "cle_inconnue=42\n");
    fclose(f);

    Config c;
    config_default(&c);
    assert(config_load(&c, "test_load.conf") == 0);

    assert(c.width == 800);
    assert(c.height == 720);
    assert(c.volume == 0.5f);
    assert(c.speed_battle == SPEED_SKIP);
    assert(c.border_mult[BORDER_GOLD] == 4.5f);
    assert(c.border_mult[BORDER_SILVER] == 2.0f);
    assert(c.packs_per_hour == 5);
    assert(c.max_packs == 10);

    assert(config_load(&c, "fichier_absent.conf") == -1);

    remove("test_load.conf");
    printf("test_config_load : OK\n");
}

static void test_config_save(){
    Config a;
    config_default(&a);
    a.width = 1024;
    a.speed_battle = SPEED_X2;
    a.border_mult[BORDER_RAINBOW] = 7.5f;

    assert(config_save(&a, "test_save.conf") == 0);

    Config b;
    config_default(&b);
    assert(config_load(&b, "test_save.conf") == 0);

    assert(b.width == 1024);
    assert(b.height == a.height);
    assert(b.volume == a.volume);
    assert(b.speed_battle == SPEED_X2);
    for (int i = 0; i < BORDER_NB; i++) {
        assert(b.border_mult[i] == a.border_mult[i]);
    }
    assert(b.packs_per_hour == a.packs_per_hour);
    assert(b.max_packs == a.max_packs);

    remove("test_save.conf");
    printf("test_config_save : OK\n");
}

int main(){
    test_player_init();
    test_player_xp_to_next();
    test_player_add_xp();
    test_player_spend();

    test_ini_parse_line();
    test_trim();
    test_config_default();
    test_config_load();
    test_config_save();

    Config cfg;
    config_default(&cfg);

    if (config_load(&cfg, "config.conf") != 0) {
        printf("config.conf introuvable : création avec les valeurs par défaut.\n");
        config_save(&cfg, "config.conf");
    }

    printf("\nConfiguration chargée :\n");
    printf("  fenêtre : %d x %d\n", cfg.width, cfg.height);
    printf("  volume : %.2f\n", cfg.volume);
    printf("  vitesse de combat : %d\n", cfg.speed_battle);
    printf("  multiplicateur gold : %.2f\n", cfg.border_mult[BORDER_GOLD]);
    printf("  packs : %d par heure, %d max\n", cfg.packs_per_hour, cfg.max_packs);

    printf("Tous les tests passent.\n");

    printf("\n===== COMBAT =====\n");

    Battle combat = {
        {

            { { {"Guerrier",  35, 120, 120},
                {"Archere",   45,  80,  80},
                {"Mage",      60,  60,  60},
                {"Paladin",   25, 150, 150} }, 0 },

            { { {"Gobelin",   20,  70,  70},
                {"Orc",       40, 110, 110},
                {"Troll",     30, 160, 160},
                {"Dragon",    55, 130, 130} }, 0 }
        },
        0,
        0
    };

    int gagnant = battle_run(&combat);

    if (gagnant == -1) {
        printf("\nMatch nul apres %d tours.\n", combat.turn);
    } else {
        printf("\nVictoire du camp %d en %d tours !\n", gagnant, combat.turn);
    }

    SetTraceLogLevel(LOG_WARNING);
    InitWindow(cfg.width, cfg.height, "Card Clash");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Card Clash - resultat du combat", 40, 30, 30, DARKGRAY);

        for (int s = 0; s < 2; s++) {
            DrawText(TextFormat("Camp %d", s), 40, 75 + s * 230, 20, DARKGRAY);

            for (int i = 0; i < DECK_SIZE; i++) {
                BattleCard *c = &combat.sides[s].cards[i];
                int x = 40 + i * 170;
                int y = 100 + s * 230;

                Color fond = (c->hp > 0) ? SKYBLUE : LIGHTGRAY;
                DrawRectangle(x, y, 150, 190, fond);
                DrawRectangleLines(x, y, 150, 190, DARKGRAY);

                DrawText(c->name, x + 10, y + 10, 20, BLACK);
                DrawText(TextFormat("ATK %d", c->atk), x + 10, y + 120, 18, DARKGRAY);
                DrawText(TextFormat("PV %d/%d", c->hp, c->max_hp), x + 10, y + 150, 18,
                         (c->hp > 0) ? DARKGREEN : RED);

                if (c->hp == 0) {
                    DrawText("K.O.", x + 45, y + 60, 30, RED);
                }
            }
        }

        if (gagnant == -1) {
            DrawText("Match nul", 40, 560, 30, DARKGRAY);
        } else {
            DrawText(TextFormat("Victoire du camp %d !", gagnant), 40, 560, 30, DARKGREEN);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}