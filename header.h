#ifndef _HR_
#define _HR_

#include "libdragon.h"
#include <malloc.h>
#include <math.h>
#include <stdlib.h>

/* Strings */
/*
    Source language: toki pona
        English translation by Digi-Space Productions
        shit Ukranian translation by above
        Polish translation by bigtimegoat
        Japanese translation (poorly) done by Digi-Space Productions

*/
#define LANG_CNT 5

/* 
    English ('Murica),
    toki pona (kepeken sitelen pona),
    Ukranian,
    Polish,
    Japanese (kanjiless)
*/

uint8_t languageCurrent = 0;
static const char *UI_text[][LANG_CNT] = {
    {   "Start Game",  "󱥄󱥇󱤉󱤻",
        "Почати Гру", "Zacznij Grę",
        "ゲームかいし"
    },

    {   "English",     "󱥬󱥔",
        "Українська",  "Polski",
        "にほんご"
    },

    {   "SCORE:",      "󱤽󱥣󱦝",
        "РАХУНОК:",     "WYNIK:",
        "スコア:"
    },

    {   "TIME:",       "󱥫󱦝",
        "ГРИ:",         "CZAS",
        "じかん:"
    },

    {   "Paused",       "󱤻󱤧󱤢",
        "Пауза",        "Pauza",
        "ゲームーいちじていし"
    },

    {
        "Wizard Critter 64", "",
        "Чарівний Тварина 64", "Czarodziej Stworek 64",
        "ウィザードクリーチャー64"
    },

    {
        "Have a break...",      "󱥄󱤢󱦜󱦜󱦜",
        "Відпочиньте...",       "Odpocznij sobie.",
        "きゅうけいしてください。"
    },

    /* 

        mi pilin e ni:
            ilo pi pali ilo li pakala.
            toki ni li weka la ilo li pakala
            toki ni li lon la ilo li pona

            seme li ni????
            pakala.

    */
    {
        "Why do I need this?",              "no idea!",
        "For some fucking reason the compiler wants this",               "so FUCK",
        "????",
        //"????",
        //"????",
        //"????",
        //"????",
        //"????",
    },

    {
        "Credits",              "󱤪󱥍󱤑󱥉",
        "Творці",               "Twórcy",
        "クレジット"
    },

    {
        "Yes",  "󱤬",
        "Так",  "Tak",
        "はい"
    },

    {
        "No",  "󱤂",
        "Ні",  "Nie",
        "いいえ"
    },

    {
        "Done",     "󱥐",
        "Готово",   "Zrobione",
        "かんりょう"
    },

    {
        "Lead Programmer - Digi-Space Productions", "󱤑󱤤󱥍󱤎󱥬 - Digi-Space Productions\n󱤑󱦐󱤋󱦒󱥝󱦒󱤌󱦒󱦑󱦜󱦐󱥐󱦒󱤉󱦒󱥝󱦒󱤌󱦒󱦑",
        "Провідний програміст - Digi-Space Productions", "Główny programista - Digi-Space Productions",
        "リードプログラマー - Digi-Space Productions\nデジスペース・プロダクションズ"
    },

    {
        "Lead Musician - CandiedCat", "󱤑󱤤󱥍󱤕󱤻 - CandiedCat\n󱤑󱦗󱦘󱦐󱤔󱤄󱦆󱥪󱤉󱦑󱦜󱦐󱦀󱤄󱥧󱥄󱦑",
        "Провідний музикант - CandiedCat", "Muzyk prowadzący - CandiedCat",
        "リードミュージシャン - CandiedCat"
    },

    {
        "Polish Translator - bigtimegoat", "󱤑󱤆󱥍󱥬󱦐󱥒󱥄󱥣󱥰󱤖󱤀󱦑 - bigtimegoat\n󱥢󱦐󱤀󱥉󱤌󱦑",
        "Перекладач польської мови - bigtimegoat", "polskie tłumaczenie - bigtimegoat",
        "ポーランドごほんやくしゃ - bigtimegoat"
    },

    {
        "Copyright © 2026 Digi-Space Productions\nAll rights reserved.", "󱤻󱥁󱤧󱥉󱥧󱤑Digi-Space Productions\n󱥆󱤧󱤓󱤉󱤄󱥍󱤻󱥁",
        "Авторське право 2026 Digi-Space Productions\nУсі права захищено.", "Copyright © 2026 Digi-Space Productions\nWszelkie prawa zastrzeżone.",
        "ちょさくけん © 2026 Digi-Space Productions\nむだんふくしゃ・てんさいきんじます。"
    },

    {
        "Last life!",   "󱥁󱤧󱤃󱥐󱥞󱤀",
        "Останнє життя!", "Ostatnie życie!",
        "これがきみにとってさいごのチャンスだ！"
    },

    {
        "Shoot your walls to heal them!",   "󱥄󱥌󱥜󱥵󱥩󱥟󱤡󱥞󱥔󱤉󱥆󱤀",
        "Стріляй у стіни, щоб їх відновити!", "Strzelaj w ściany, aby je naprawić!",
        "まほうで かべをうって なおそう！"
    }
};

#define TEXT_STARTGAME 0
#define TEXT_CURNTLANG 1
#define TEXT_SCORECURR 2
#define TEXT_TIMECNTER 3
#define TEXT_PAUSEDGAM 4
#define TEXT_GAMETITLE 5
#define TEXT_RESTINGZN 6
#define TEXT_OPCREDITS 8

#define UI_BUTTON_YES_ 9
#define UI_BUTTON_NO__ 10
#define UI_BUTTON_DONE 11

#define CREDITS_LDCODE 12
#define CREDITS_LDMUSI 13
#define CREDITS_LDGBRS 14

#define LEGAL_COPYRGHT 15

#define TEXT_LASTLIFE_ 16
#define TEXT_HOWTOBASC 17

static float spawnRate = 1.5f;
static uint64_t score = 0;

#define PLAYER_SPEED 180.0f
#define PLAYER_RADIUS 8.0f
#define MAX_POWERUPS 8
#define MAX_ENEMIES 16
#define MAX_BULLETS 512
#define ENEMY_SPEED_MIN 60.0f
#define ENEMY_SPEED_MAX 120.0f
#define BULLET_SPEED 320.0f
#define ENEMY_RADIUS 6.0f
#define BULLET_RADIUS 4.0f
#define POWERUP_RADIUS 8.0f
#define LAST_TYPE_PWR 2

/* Menu */
#define GAME_MENU_MAIN      0
#define GAME_MENU_GAMEOVR   255
#define GAME_MENU_CREDITS   1

/* State */
#define GAMESTATE_MENU 0
#define GAMESTATE_GAME 1

uint8_t gameState     = GAMESTATE_MENU;
uint8_t currentOption = 0;
uint8_t currentMenu   = GAME_MENU_MAIN;
uint8_t currentWave = 0;
uint8_t cakeAlive = 1;

static float player_x, player_y;
static sprite_t *gameLogo;
static sprite_t *bgGrid;
static sprite_t *gamePause_ditherPattern;
static sprite_t *orb_sprite;
static sprite_t *playerHP_sprite;
static sprite_t *shadow_sprite;
static sprite_t *healingOrb;
static sprite_t *cakeSprite;

static sprite_t *aim_sprite[2];
static sprite_t *wall_sprite[4];

static sprite_t *powerupsSprite[2];

static sprite_t *playerGuy[2];
static sprite_t *playerLife[2];
static sprite_t *fyrBall[4];

static sprite_t *kin[2];
static sprite_t *oko[2];
static sprite_t *lin[2];

/* sound */
#define CHANNEL_SFX1    0
#define CHANNEL_SFX2    1
#define CHANNEL_MUSIC   2

wav64_t *fireBlast;
wav64_t *heavyFire;
wav64_t *enemyHit;
wav64_t *playerHit;
wav64_t *playerDie;
wav64_t *wallHit;
wav64_t *wallBreak;
wav64_t *powerUp;
wav64_t *menuSelect;
wav64_t *menuEnter;

xm64player_t xm;
xm64player_t xm2;

/* font */
rdpq_font_t *fairfax;
#define FONT_FAIRFAX 1

static float angle = 0.0f;
static int wall_hits[4] = {0,0,0,0};
static float wall_cooldown[4] = {0,0,0,0};
static float wall_shake[4] = {0,0,0,0};
static float delta_time = 0.0f;
static float delta_time_unscaled = 0.0f;
static float delta_time_scale = 1.0f;
static uint32_t last_ticks = 0;

static float aim_x = 1.0f;
static float aim_y = 0.0f;

static int player_hp = 3;
static int player_lives = 3;
float enemySpeedMult = 1;

#include "types.h"

static enemy_t      enemies[MAX_ENEMIES];
static powerup_t    powerups[MAX_POWERUPS];
static bullet_t     bullets[MAX_BULLETS];
static float enemy_spawn_accum = 0.0f;

#include "helper.h"

static float fireCooldown = 0;
static float fireCooldownMax = 0.25f;
int projectilesAtOnce = 0;
uint8_t pause = 0;
const float playerRespawnTime = 3;
float playerRespawnTimeCurrent = 0;

uint8_t frameGM = 0;
uint8_t isInBreak = 0;
float timeTilEndEnds = 0;

#endif