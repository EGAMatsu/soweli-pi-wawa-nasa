#ifndef _TH_
#define _TH_

#include "header.h"

typedef struct {
    float x, y;
    float ox, oy;
    float speed;
    int type;
    int active;
    float t;
    float angle;
    uint8_t isLookingAtPlayer;
    uint8_t hp; /* tenpo kama la o pali pona e ni */
} enemy_t;

typedef struct {
    float x, y;
    float vx, vy;
    int active;
    uint8_t type;
    float time;
} bullet_t;

typedef struct {
    float x, y;
    int active;
    uint8_t type;
} powerup_t;

#endif