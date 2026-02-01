#ifndef HELP_H_
#define HELP_H_

uint8_t soundsQueued = 0;
wav64_t *soundQueue[8];

void format_time(float seconds, char *out, size_t outSize) {
    if (!out || outSize == 0) return;

    int total_ms = (int)roundf(seconds * 1000.0f);
    int mins = total_ms / 60000;
    int secs = (total_ms % 60000) / 1000;
    int ms   = total_ms % 1000;

    snprintf(out, outSize, "%d:%02d.%02d", mins, secs, ms / 10);
}

float clamp(float v, float m, float mx) {
    if (v > mx) {
        return mx;
    }
    if (v < m) {
        return m;
    }
    return v;
}

void queueSound(wav64_t *sound, uint8_t a) {
    /*if (soundsQueued >= 8) return;
    soundQueue[soundsQueued] = sound;
    soundsQueued++;*/
    /*uint8_t offs = 0;
    while (mixer_ch_playing(offs+4)) {
        offs++;
        offs%=32;
    }
    offs+=4;
    wav64_play(sound, offs);
    soundsQueued++;*/
    wav64_play(sound, a);
}

static float frand() {
    return (float)rand() / (float)RAND_MAX;
}

static float frand_range(float a, float b) {
    return a + frand() * (b - a);
}

float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

static void closest_point_on_segment(float ax, float ay, float bx, float by, float px, float py, float *cx, float *cy)
{
    float vx = bx - ax;
    float vy = by - ay;
    float wx = px - ax;
    float wy = py - ay;
    float len2 = vx*vx + vy*vy;
    float t = len2 > 0.0f ? (vx*wx + vy*wy) / len2 : 0.0f;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    *cx = ax + t * vx;
    *cy = ay + t * vy;
}

static void spawn_enemy()
{
    int alive[4];
    int aliveCount = 0;

    for (int i = 0; i < 4; i++) {
        if (wall_hits[i] <= 12 && wall_cooldown[i] <= 0.0f) {
            alive[aliveCount++] = i;
        }
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            int w = display_get_width();
            int h = display_get_height();
            int side = rand() % 4;
            float x = 0.0f, y = 0.0f;
            if (side == 0) {
                x = (float)(rand() % w);
                y = 0.0f;
            } else if (side == 1) {
                x = (float)(rand() % w);
                y = (float)h;
            } else if (side == 2) {
                x = 0.0f;
                y = (float)(rand() % h);
            } else {
                x = (float)w;
                y = (float)(rand() % h);
            }
            enemies[i].x = x;
            enemies[i].y = y;
            enemies[i].speed = frand_range(ENEMY_SPEED_MIN, ENEMY_SPEED_MAX) * enemySpeedMult;
            enemies[i].type = floor(frand_range(0, 5));
            if (enemies[i].type > 3) {
                enemies[i].type = 3;
            }
            if (cakeAlive) {
                enemies[i].isLookingAtPlayer = rand() & 2;
            } else {
                enemies[i].isLookingAtPlayer = 1;
            }
            enemies[i].t = 0;
            enemies[i].angle = frand_range(0, M_PI * 2);
            enemies[i].active = 1;
            uint8_t health = currentWave;
            health -= (int)frand_range(0, 1);
            if (health < 1) {
                health = 1;
            }
            enemies[i].hp = health;
            if (enemies[i].type == 1) {
                enemies[i].hp++;
            }
            break;
        }
    }
}

static uint32_t decode_utf8(const unsigned char **s) {
    const unsigned char *p = *s;
    uint32_t cp;

    if (p[0] < 0x80) {
        cp = p[0];
        *s += 1;
    } else if ((p[0] >> 5) == 0x6) {
        cp = ((p[0] & 0x1F) << 6) |
             (p[1] & 0x3F);
        *s += 2;
    } else if ((p[0] >> 4) == 0xE) {
        cp = ((p[0] & 0x0F) << 12) |
             ((p[1] & 0x3F) << 6) |
             (p[2] & 0x3F);
        *s += 3;
    } else if ((p[0] >> 3) == 0x1E) {
        cp = ((p[0] & 0x07) << 18) |
             ((p[1] & 0x3F) << 12) |
             ((p[2] & 0x3F) << 6) |
             (p[3] & 0x3F);
        *s += 4;
    } else {
        cp = p[0];
        *s += 1;
    }

    return cp;
}

size_t utf8_len(const char *s) {
    size_t len = 0;
    const unsigned char *p = (const unsigned char *)s;

    while (*p) {
        uint32_t cp = decode_utf8(&p);

        if ((cp >= 0x3040 && cp <= 0x309F) ||   /* hiragana */
            (cp >= 0x30A0 && cp <= 0x30FF) ||   /* katakana */
            (cp >= 0x31F0 && cp <= 0x31FF) ||   /* other jp bs */
            (cp >= 0xF1900 && cp <= 0xF19FF))  {/* sitelen pona */
            
            len += 2;
        } else {
            len += 1;
        }
    }

    return len;
}

void draw_text(int font, int x, int y, char *text) {
    rdpq_font_style(fairfax, 0, &(rdpq_fontstyle_t){
        .color = RGBA32(0, 0, 0, 255),
        .outline_color = RGBA32(0, 0, 0, 255),
	});
    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {
            rdpq_text_print(NULL, font, x+i, y+j, text);
        }
    }
    rdpq_font_style(fairfax, 0, &(rdpq_fontstyle_t){
        .color = RGBA32(255, 255, 255, 255),
        .outline_color = RGBA32(0, 0, 0, 255),
	});

    rdpq_text_print(NULL, font, x, y, text);
}

inline void defaultModeStuff() {
    rdpq_set_mode_standard();
        rdpq_mode_alphacompare(255);
}

void spawnPlayer();

#endif