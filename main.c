#include "header.h"
float timer = 0;
float gameTimer = 0;
float gameTimerOLD = 0;
bool repairMode = false;

/*

    Hey for those viewing this, this codebase is shit; expect
        any future releases to be entirely redone LOL
        

*/

/*

    Todo, add thing player protects
    todo, THE FUCKING THEME (repair the walls during breaks)
    todo, update the compiler/toolchain to see if that fixes the
          WEIRD ass bugs i was dealing with.

*/

void renderScore();

static void update_enemies()
{
    float cx = display_get_width() / 2.0f;
    float cy = display_get_height() / 2.0f;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;

        /* update timers */
        enemies[i].t += delta_time; 
        
        /* what target? */
        float tx = (enemies[i].isLookingAtPlayer) ? player_x : cx;
        float ty = (enemies[i].isLookingAtPlayer) ? player_y : cy;

        /* calc dir vect */
        float dx = tx - enemies[i].x;
        float dy = ty - enemies[i].y;
        float len = sqrtf(dx * dx + dy * dy);

        float nx = 0, ny = 0;
        if (len > 1.0f) { /* calculate if not on target */
            nx = dx / len;
            ny = dy / len;
        } else {
            continue; 
        }

        switch (enemies[i].type)
        {
            case 0:
            case 1:
                /* leroy */
                enemies[i].x += nx * enemies[i].speed * delta_time;
                enemies[i].y += ny * enemies[i].speed * delta_time;
                break;

            case 2:
            {
                /* le ziggy */
                float zig = sinf(enemies[i].t * 5.0f) * 0.8f; 
                float zx = nx * cosf(zig) - ny * sinf(zig);
                float zy = nx * sinf(zig) + ny * cosf(zig);

                enemies[i].x += zx * enemies[i].speed * delta_time;
                enemies[i].y += zy * enemies[i].speed * delta_time;
            }
            break;

            case 3:
            {
                /* slither */
                enemies[i].angle += 4.0f * delta_time;

                enemies[i].x += nx * enemies[i].speed * delta_time;
                enemies[i].y += ny * enemies[i].speed * delta_time;

                enemies[i].x += cosf(enemies[i].angle) * 50.0f * delta_time;
                enemies[i].y += sinf(enemies[i].angle) * 50.0f * delta_time;
            }
            break;

            case 4:
            {
                /* sinny */
                float wave = sinf(enemies[i].t * 6.0f) * 100.0f;

                float px = -ny;
                float py = nx;

                enemies[i].x += nx * enemies[i].speed * delta_time;
                enemies[i].y += ny * enemies[i].speed * delta_time;
                
                enemies[i].x += px * wave * delta_time;
                enemies[i].y += py * wave * delta_time;
            }
            break;
        }
    }
}

static void update_bullets()
{
    int w = display_get_width();
    int h = display_get_height();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) continue;
        bullets[i].x += bullets[i].vx * delta_time;
        bullets[i].y += bullets[i].vy * delta_time;
        bullets[i].time += delta_time + frand_range(0, 67);
        if (bullets[i].x < -16 || bullets[i].x > w + 16 || bullets[i].y < -16 || bullets[i].y > h + 16) {
            bullets[i].active = 0;
        }
    }
}

static void collide_bullets_enemies()
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) continue;
        
        if (bullets[i].type == 1) continue;

        for (int j = 0; j < MAX_ENEMIES; j++) {
            if (!enemies[j].active) continue;
            float dx = bullets[i].x - enemies[j].x;
            float dy = bullets[i].y - enemies[j].y;
            float r = BULLET_RADIUS + ENEMY_RADIUS;
            float dropPwr = frand_range(0, 1);
            if (dx*dx + dy*dy < r*r) {
                bullets[i].active = 0;
                enemies[j].hp--;
                if (enemies[j].hp == 0) {
                    enemies[j].active = 0;
                    score += 5;
                }
                wav64_play(enemyHit, 5);
                score += 5;

                if (enemies[i].isLookingAtPlayer) {
                    score += 100;
                }
                if (dropPwr > 0.9f) {
                    for (int k = 0; k < MAX_POWERUPS; k++) {
                        if (powerups[k].active) continue;
                        powerups[k].active = 1;
                        powerups[k].type = (int)floor(frand_range(0, 65535))%LAST_TYPE_PWR;
                        powerups[k].x = enemies[j].x;
                        powerups[k].y = enemies[j].y;
                        break;
                    }
                }
                break;
            }
        }
    }
}

static void collide_player_enemies()
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        float dx = player_x - enemies[i].x;
        float dy = player_y - enemies[i].y;
        float r = PLAYER_RADIUS + ENEMY_RADIUS;
        if ((dx*dx + dy*dy < r*r) && (player_hp != 0)) {
            enemies[i].active = 0;
            enemies[i].hp = 0;
            player_hp--;
            if ((player_hp <= 0) && (player_lives != 0)) {
                player_lives--;
                player_x = -65535;
                player_y = -65535;
                wav64_play(playerDie, 12);
                playerRespawnTimeCurrent = playerRespawnTime;
            } else {
                wav64_play(playerHit, 11);
            }
        }
    }
}

static void collide_player_powerups()
{
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (!powerups[i].active) continue;
        float dx = player_x - powerups[i].x;
        float dy = player_y - powerups[i].y;
        float r = PLAYER_RADIUS + POWERUP_RADIUS;
        if (dx*dx + dy*dy < r*r) {
            powerups[i].active = 0;
            score += 50;
            wav64_play(powerUp, 8);
            switch (powerups[i].type) {
                case(0):
                    fireCooldownMax = fireCooldownMax * 0.91f;
                    spawnRate -= 0.1f;
                break;

                case(1):
                    projectilesAtOnce++;
                    if (projectilesAtOnce > 5) {
                        projectilesAtOnce = 5;
                    }
                    spawnRate -= 0.175f;
                break;
            }
            return;
        }
    }
}

static void collide_walls()
{
    if (gameState != GAMESTATE_GAME)
        return;

    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;

    const float WALL_RADIUS = 32.0f;

    /* bullets */
    for (int b = 0; b < MAX_BULLETS; b++) {
        if (!bullets[b].active || bullets[b].type != 1) continue;

        float dx = bullets[b].x - cx;
        float dy = bullets[b].y - cy;
        float dist2 = dx*dx + dy*dy;
        float r = WALL_RADIUS + BULLET_RADIUS;

        if (dist2 < r*r) {
            int repairable[4];
            int repairableCount = 0;
            for (int i = 0; i < 4; i++) {
                /* only repair when alive */
                if (wall_hits[i] > 0 && wall_hits[i] <= 12) {
                    repairable[repairableCount++] = i;
                }
            }
            if (repairableCount > 0) {
                int idx = repairable[rand() % repairableCount];
                wall_hits[idx]--;
                wall_shake[idx] = 0.2f;
                wav64_play(powerUp, 8);
            }
            bullets[b].active = 0;
        }
    }

    /* enemy */
    for (int e = 0; e < MAX_ENEMIES; e++) {
        if (!enemies[e].active) continue;

        float dx = enemies[e].x - cx;
        float dy = enemies[e].y - cy;
        float dist2 = dx*dx + dy*dy;
        float r = WALL_RADIUS + ENEMY_RADIUS;

        if (dist2 < r*r) {
            int alive[4];
            int aliveCount = 0;

            for (int i = 0; i < 4; i++) {
                if (wall_hits[i] <= 12 && wall_cooldown[i] <= 0.0f) {
                    alive[aliveCount++] = i;
                }
            }

            /* only collide if a wall exists */
            if (aliveCount > 0) {
                int idx = alive[rand() % aliveCount];
                wall_hits[idx]++;
                if (enemies[e].type == 2) {
                    wall_hits[idx]+=2;
                }
                wall_cooldown[idx] = 0.5f;
                wall_shake[idx] = 0.5f;
                if (wall_hits[idx] < 11) {
                    wav64_play(wallHit, 6);
                } else if (wall_hits[idx] == 12) {
                     /* wall is gone */
                    wav64_play(wallBreak, 7);
                }
                enemies[e].active = 0;
            }
        }
    }
}

static void collide_cake()
{
    /* only perform if needed */
    if (gameState != GAMESTATE_GAME || !cakeAlive)
        return;

    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;
    const float CAKE_RADIUS = 12.0f;

    for (int e = 0; e < MAX_ENEMIES; e++) {
        if (!enemies[e].active) continue;

        float dx = enemies[e].x - cx;
        float dy = enemies[e].y - cy;
        float dist2 = dx * dx + dy * dy;

        /* chk for collision */
        float collisionDist = CAKE_RADIUS + ENEMY_RADIUS;
        if (dist2 < collisionDist * collisionDist) {
            /* players cake has been eaten */
            cakeAlive = 0;
            enemies[e].active = 0;

            wav64_play(playerDie, 9);
            
            /* exit */
            return;
        }
    }
}

static void spawn_bullet()
{
    uint8_t proj = projectilesAtOnce;
    if (isInBreak) {
        proj = 0;
    }
    int count = proj+1;

    float len = sqrtf(aim_x*aim_x + aim_y*aim_y);
    if (len <= 0.0f) return;
    float base_dx = aim_x / len;
    float base_dy = aim_y / len;

    float spread = 0.25f; 
    float half = (count - 1) * 0.5f;

    //wav64_play(fireBlast, 1);
    if (count < 3) {
        wav64_play(fireBlast, 4);
    } else {
        wav64_play(heavyFire, 4);
    }
    

    for (int p = 0; p < count; p++) {
        float offset = ((p - half) * spread) + frand_range(-0.0872665, 0.0872665);
        float s = sinf(offset);
        float c = cosf(offset);
        float dx = base_dx * c - base_dy * s;
        float dy = base_dx * s + base_dy * c;

        for (int i = 0; i < MAX_BULLETS; i++) {
            if (!bullets[i].active) {
                bullets[i].x = player_x + dx * (PLAYER_RADIUS + 4.0f);
                bullets[i].y = player_y + dy * (PLAYER_RADIUS + 4.0f);
                bullets[i].vx = dx * BULLET_SPEED;
                bullets[i].vy = dy * BULLET_SPEED;
                bullets[i].active = 1;
                bullets[i].time = timer;
                if (isInBreak) {
                    bullets[i].type = 1;
                } else {
                    bullets[i].type = 0;
                }
                break;
            }
        }
    }
}

float playerbobMult = 0;
float playerBob = 0;
void render()
{
    surface_t *disp = display_get();
    rdpq_attach_clear(disp, NULL);

    /* BG */
    rdpq_set_mode_fill(RGBA32(0x37, 0x94, 0x6e, 0xFF));
        rdpq_fill_rectangle(0, 0, display_get_width(), display_get_height()); 
        
    defaultModeStuff();

    /*rdpq_mode_filter(FILTER_BILINEAR);*/

    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;

    rdpq_sprite_blit(bgGrid, cx, cy, &(rdpq_blitparms_t){
        .cx = bgGrid->width / 2,
        .cy = bgGrid->height / 2,
    });

    /* render walls */
    for (int i = 0; i < 4; i++) {
        if (wall_hits[i] > 12) continue;

        float jitter_x = 0.0f;
        float jitter_y = 0.0f;

        if (wall_shake[i] > 0.0f) {
            jitter_x = (frand() * 6.0f) - 3.0f;
            jitter_y = (frand() * 6.0f) - 3.0f;
        }

        float a = angle + (M_PI/2) * i;
        int frame = wall_hits[i] / 3;
        if (frame > 3) frame = 3;

        rdpq_sprite_blit(wall_sprite[frame], (int)(cx + jitter_x), (int)(cy + jitter_y), &(rdpq_blitparms_t){
            .cx = 0,
            .cy = 32,
            .theta = a
        });
    }

    if (cakeAlive) {
        rdpq_sprite_blit(shadow_sprite, (int)cx, (int)cy+4, &(rdpq_blitparms_t){
            .cx = shadow_sprite->width / 2,
            .cy = shadow_sprite->height / 2
        });

        rdpq_sprite_blit(cakeSprite, (int)cx, (int)(cy-8) - (floor(sin(gameTimer*2) * 4)), &(rdpq_blitparms_t){
            .cx = cakeSprite->width / 2,
            .cy = cakeSprite->height / 2,
        });
    }


    /* powerups */
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (!powerups[i].active) continue;
        sprite_t *sprPwr = powerupsSprite[powerups[i].type];
        rdpq_sprite_blit(sprPwr, (int)powerups[i].x, (int)powerups[i].y, &(rdpq_blitparms_t){
            .cx = sprPwr->width / 2,
            .cy = sprPwr->height / 2,
        });
    }

    /* enemies (placeholder) */
    /* TODO: FINISH THE FUCKING GRAPHICS */
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        float vx = enemies[i].ox - enemies[i].x;
        float vy = enemies[i].oy - enemies[i].y;
        enemies[i].ox = enemies[i].x;
        enemies[i].oy = enemies[i].y;
        uint8_t sprDir = (vy > 0.5f);
        uint8_t flip =   (vx > 0.0f);
        if (sprDir && (enemies[i].type != 0)) {
            flip = 0;
        }
        uint8_t canFlip_orChange = (enemies[i].type == 2);
        sprite_t *spr;
        switch (enemies[i].type) {
            case 0:
                spr = kin[sprDir];
            break;
            case 1:
                spr = oko[sprDir];
            break;
            default:
            case 2:
                spr = orb_sprite;
                flip = 0;
            break;
            case 3:
                spr = lin[sprDir];
            break;
        }
        rdpq_sprite_blit(spr, (int)enemies[i].x, (int)enemies[i].y, &(rdpq_blitparms_t){
            .cx = spr->width / 2,
            .cy = spr->height / 2,
            .flip_x = flip,
        });
    }

    /* projectiles */
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) continue;

        if (bullets[i].type == 0) {
            int frame = ((int)(bullets[i].time))%4;
            sprite_t *spr = fyrBall[frame];
            rdpq_sprite_blit(spr, (int)bullets[i].x, (int)bullets[i].y, &(rdpq_blitparms_t){
                .cx = spr->width / 2,
                .cy = spr->height / 2,
            });
        } else {
            rdpq_sprite_blit(healingOrb, (int)bullets[i].x, (int)bullets[i].y, &(rdpq_blitparms_t){
                .cx = healingOrb->width / 2,
                .cy = healingOrb->height / 2,
            });
        }
    }

    /* Draw player */
    if (player_hp != 0) {
        uint8_t playerSpr = (aim_y < -0.5f);
        
        rdpq_sprite_blit(shadow_sprite, (int)player_x, (int)player_y + 12, &(rdpq_blitparms_t){
            .cx = shadow_sprite->width / 2,
            .cy = shadow_sprite->height / 2
        });
        
        rdpq_sprite_blit(playerGuy[playerSpr], (int)player_x, (int)player_y - floor((abs(sin(playerBob)*4) * playerbobMult)), &(rdpq_blitparms_t){
            .cx = playerGuy[playerSpr]->width / 2,
            .cy = playerGuy[playerSpr]->height / 2,
            .flip_x = (aim_x > 0) && !playerSpr,
            .theta = (sin(playerBob) * -0.15f)*playerbobMult
        });
    }

    /* Aim tool */
    rdpq_sprite_blit(aim_sprite[0], (int)player_x + floor(aim_x*24), (int)player_y + floor(aim_y*24), &(rdpq_blitparms_t){
        .cx = aim_sprite[0]->width / 2,
        .cy = aim_sprite[0]->height / 2,
    });

    /* lives */
    if (player_lives != 0) {
        for (int i = 0; i < player_lives; i++) {
            rdpq_sprite_blit(playerLife[0], 40 + i * orb_sprite->width, 32, &(rdpq_blitparms_t){
                .cx = playerLife[0]->width / 2,
                .cy = playerLife[0]->height / 2,
                .theta = sin(timer * 2) * 0.5f
            });
        }
    } else {
        char lastTXT[64];
        sprintf(lastTXT, "%s", UI_text[TEXT_LASTLIFE_][languageCurrent]);
        rdpq_sprite_blit(playerLife[1], 40 + floor(sin(timer) * 8), 32 + floor(cos(timer * 2) * 2), &(rdpq_blitparms_t){
            .cx = playerLife[1]->width / 2,
            .cy = playerLife[1]->height / 2,
            .theta = sin(timer) * -0.25f
        });
        draw_text(FONT_FAIRFAX, 64, 32, lastTXT);
        defaultModeStuff();
    }

    /* hp */
    for (int i = 0; i < player_hp; i++) {
        float bob = floor(sin((gameTimer*(8 * (4 - player_hp))) + (2*i)) * 4);
        rdpq_sprite_blit(playerHP_sprite, display_get_width() - 40 - i * 18, 32 + bob, &(rdpq_blitparms_t){
            .cx = playerHP_sprite->width / 2,
            .cy = playerHP_sprite->height / 2,
        }); 
    }

    //defaultModeStuff();
    if (!pause && isInBreak) {
        char inBreakText[64];
        char howToRepairWall[80];
        char inBreakTextTime[64];
        char inBreakTextTime_BFR[64];
        format_time(timeTilEndEnds-gameTimer, inBreakTextTime_BFR, 64);
        sprintf(inBreakText, "%s", UI_text[TEXT_RESTINGZN][languageCurrent]);
        sprintf(howToRepairWall, "%s", UI_text[TEXT_HOWTOBASC][languageCurrent]);
        sprintf(inBreakTextTime, "%s", inBreakTextTime_BFR);
        draw_text(FONT_FAIRFAX, cx-(utf8_len(inBreakText)*3), 32, inBreakText);
        if ((timeTilEndEnds-gameTimer) > 75) {
            draw_text(FONT_FAIRFAX, cx-(utf8_len(howToRepairWall)*3), floor(cy-8), howToRepairWall);
        }
        draw_text(FONT_FAIRFAX, cx-(utf8_len(inBreakTextTime)*3), 48, inBreakTextTime);
    }
    if (pause) {
        char pausedTXT[64];
        sprintf(pausedTXT, "%s", UI_text[TEXT_PAUSEDGAM][languageCurrent]);

        rdpq_sprite_blit(gamePause_ditherPattern, cx+frameGM, cy, &(rdpq_blitparms_t){
            .cx = gamePause_ditherPattern->width / 2,
            .cy = gamePause_ditherPattern->height / 2,
        });

        draw_text(FONT_FAIRFAX, cx-(utf8_len(pausedTXT)*3), 64, pausedTXT);
    }

    renderScore();
    rdpq_detach_show();

    frameGM = !frameGM;
}

/* Calculate deltatime */
void deltaTimeCalc() {
    uint32_t now = timer_ticks();
    if (last_ticks == 0) {
        delta_time_unscaled = 0.0f;
    } else {
        delta_time_unscaled = (float)(now - last_ticks) / TICKS_PER_SECOND;
    }
    last_ticks = now;
}

/* Update */
float oldDeltaMult = 1.0f;
float secondCounter = 0;
float minuteCounter = 0;
/* WaitTime */
#define DEFAULT_LIMIT_TIME_BEFORE_WAVE 60
#define WAIT_TIME_RELAX 79/2
float targetMinute = DEFAULT_LIMIT_TIME_BEFORE_WAVE;
float fireCD = 0;
float fireCM = 0;

void update()
{
    gameTimer += delta_time;
    secondCounter += delta_time_unscaled;
    if (secondCounter > 1) {
        secondCounter = 0;
        score += 5;
    }
    minuteCounter += delta_time;
    if (minuteCounter > targetMinute) {
        minuteCounter = 0;
        score += 50;
        if (targetMinute == DEFAULT_LIMIT_TIME_BEFORE_WAVE) {
            isInBreak = 1;
            targetMinute = WAIT_TIME_RELAX;
            timeTilEndEnds = gameTimer+WAIT_TIME_RELAX;
            xm64player_close(&xm);
            while (mixer_ch_playing(0)) {}
            xm64player_play(&xm2, 0);
            xm64player_open(&xm, "rom:/amiga_64.xm64");
            fireCM = fireCooldownMax;
            fireCooldownMax = 1;
        } else if (targetMinute == WAIT_TIME_RELAX) {
            targetMinute = DEFAULT_LIMIT_TIME_BEFORE_WAVE;
            isInBreak = 0;
            spawnRate -= 0.35f;
            enemySpeedMult += 0.125f;
            xm64player_close(&xm2);
            while (mixer_ch_playing(0)) {}
            xm64player_play(&xm, 0);
            xm64player_open(&xm2, "rom:/meantime.xm64");
            currentWave++;
            fireCooldownMax = fireCM;
        }
    }
    if (spawnRate < 0.45) {
        spawnRate = 0.45;
    }

    joypad_poll();
    joypad_buttons_t held = joypad_get_buttons_held(JOYPAD_PORT_1);
    joypad_buttons_t pressed = joypad_get_buttons_pressed(JOYPAD_PORT_1);
    struct controller_data inputs = get_keys_pressed();

    if (pressed.start) {
        if (delta_time_scale != 0) {
            oldDeltaMult = delta_time_scale;
            delta_time_scale = 0;
            pause = 1;
        } else {
            delta_time_scale = oldDeltaMult;
            pause = 0;
        }
    }

    if (!pause || (!pause && (player_hp != 0))) {
        float sx =  (float)inputs.c[0].x / 127.0f;
        float sy = -(float)inputs.c[0].y / 127.0f;
        float mag = sqrtf(sx*sx + sy*sy);
        if (mag > 0.15f) {
            aim_x = sx / mag;
            aim_y = sy / mag;
        }

        if (pressed.l) {
            repairMode = !repairMode;
        }

        if (held.d_up)    player_y -= PLAYER_SPEED * delta_time;
        if (held.d_down)  player_y += PLAYER_SPEED * delta_time;
        if (held.d_left)  player_x -= PLAYER_SPEED * delta_time;
        if (held.d_right) player_x += PLAYER_SPEED * delta_time;

        if ((held.d_up || held.d_down) || (held.d_left || held.d_right)) {
            playerBob +=  delta_time * 16;
            playerbobMult = lerp(playerbobMult, 1, delta_time * 5);
        } else {
            playerbobMult = lerp(playerbobMult, 0, delta_time * 8);
        }

        if (held.z && (player_hp > 0)) {
            if (fireCooldown <= 0) {
                spawn_bullet();
                fireCooldown = fireCooldownMax;
            }
        }
    }
    if (playerRespawnTimeCurrent >= 0) {
        playerRespawnTimeCurrent-=delta_time;
    }
    if ((playerRespawnTimeCurrent < 0) && (player_hp == 0)) {
        player_hp = 3;
        spawnPlayer();
        playerRespawnTimeCurrent = 0;
    }

    fireCooldown -= delta_time;
    if (fireCooldown < 0) {
        fireCooldown = 0;
    }

    if (player_hp != 0) {
        if (player_x < PLAYER_RADIUS) player_x = PLAYER_RADIUS;
        if (player_y < PLAYER_RADIUS) player_y = PLAYER_RADIUS;
        if (player_x > display_get_width() - PLAYER_RADIUS) player_x = display_get_width() - PLAYER_RADIUS;
        if (player_y > display_get_height() - PLAYER_RADIUS) player_y = display_get_height() - PLAYER_RADIUS;
    }

    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;
    float dx = player_x - cx;
    float dy = player_y - cy;
    float dist = sqrtf(dx*dx + dy*dy);
    float min_r = 32.0f + PLAYER_RADIUS;

    int alive[4];
    int aliveCount = 0;

    for (int i = 0; i < 4; i++) {
        if (wall_hits[i] <= 12 && wall_cooldown[i] <= 0.0f) {
            alive[aliveCount++] = i;
        }
    }
    if (aliveCount > 0) {
        if (dist > 0.0f && dist < min_r) {
            float nx = dx / dist;
            float ny = dy / dist;
            player_x = cx + nx * min_r;
            player_y = cy + ny * min_r;
        }
    }

    angle += 0.6f * delta_time;

    for (int i = 0; i < 4; i++) {
        if (wall_cooldown[i] > 0.0f) {
            wall_cooldown[i] -= delta_time;
            if (wall_cooldown[i] < 0.0f) wall_cooldown[i] = 0.0f;
        }
        if (wall_shake[i] > 0.0f) {
            wall_shake[i] -= delta_time;
            if (wall_shake[i] < 0.0f) wall_shake[i] = 0.0f;
        }
    }

    if (!isInBreak) {
        enemy_spawn_accum += delta_time;
        if (enemy_spawn_accum > spawnRate) {
            enemy_spawn_accum = 0.0f;
            spawn_enemy();
        }
    }

    if (pressed.r /*&& pressed.l*/) {
        spawnRate -= 0.2f;
    }

    update_enemies();
    update_bullets();
    collide_bullets_enemies();
    collide_player_enemies();
    collide_player_powerups();
    collide_walls();
    collide_cake();

    gameTimerOLD = gameTimer;

    if (!cakeAlive) {
        player_lives = 0;
    }
}

void spawnPlayer() {
    /* Put player in center */
    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;
    int off = (rand() % 161) - 80;
    if (rand() & 1) {
        player_x = cx + off;
        player_y = cy;
    } else {
        player_x = cx;
        player_y = cy + off;
    }
}
void startGame() {
    spawnPlayer();

    player_hp = 3;
    player_lives = 3;

    enemy_spawn_accum = 0.0f;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].active = 0;
    }
    for (int i = 0; i < MAX_POWERUPS; i++) {
        powerups[i].active = 0;
    }
    for (int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].active = 0;
    }

    for (int i = 0; i < 4; i++) {
        wall_hits[i] = 0;
    }

    fireCooldownMax = 0.25f;
    projectilesAtOnce = 0;
    spawnRate = 1.5f;
    enemySpeedMult = 1;
}

int audiosz;
void initAudio() {
    audio_init(48000, 4);
	mixer_init(32);
    wav64_init_compression(3);

    xm64player_open(&xm, "rom:/untitled.xm64");
    xm64player_open(&xm2, "rom:/meantime.xm64");
    xm64player_play(&xm, 0);

    /* Load sounds */
    fireBlast   = wav64_load("rom:/castFire.wav64", NULL);
    enemyHit    = wav64_load("rom:/hitHurt.wav64", NULL);
    wallHit     = wav64_load("rom:/wallHit.wav64", NULL);
    wallBreak   = wav64_load("rom:/wallBreak.wav64", NULL);
    powerUp     = wav64_load("rom:/powerUp.wav64", NULL);
    menuSelect  = wav64_load("rom:/select.wav64", NULL);
    menuEnter   = wav64_load("rom:/enter.wav64", NULL);
    playerHit   = wav64_load("rom:/playerHit.wav64", NULL);
    playerDie   = wav64_load("rom:/playerDie.wav64", NULL);
    heavyFire   = wav64_load("rom:/heavyFire.wav64", NULL);
}

int chk = 0;
void audioUpdate() {
    uint8_t chOffs = 3;
    if (audio_can_write()) {
    //while (!audio_can_write()) {}
    int16_t *out = audio_write_begin();
                audiosz = audio_get_buffer_length();
                mixer_poll(out, audiosz);
                /*for (int i = 0; i < soundsQueued; i++) {
                    if (soundQueue[i] == NULL) continue;

                    if (mixer_ch_playing(i)) { chOffs++; }
                    uint8_t chDes = i+chOffs;
                    if (chDes <= 32) {
                        wav64_play(soundQueue[i], i+chOffs);
                    }

                    soundQueue[i] = NULL;
                }
                soundsQueued = 0;*/
                audio_write_end();
    }
    chk++;
}

int8_t menuOption = 0;
void initMenu() {
    currentOption = 0;
    currentMenu   = 0;
    menuOption    = 0;

    xm64player_close(&xm);
    xm64player_close(&xm2);

    xm64player_open(&xm, "rom:/untitled.xm64");
    xm64player_play(&xm, 0);
}

void menuUpdate() {
    gameTimer = 0;
    joypad_poll();
    joypad_buttons_t pressed = joypad_get_buttons_pressed(JOYPAD_PORT_1);

    /* TEMP */
    if (currentMenu == GAME_MENU_GAMEOVR) {
        currentMenu = GAME_MENU_MAIN;
    }
    switch (currentMenu) {
        case GAME_MENU_MAIN:
            if (pressed.d_up) {
                menuOption--;
                wav64_play(menuSelect, 9);
            }
            if (pressed.d_down) {
                menuOption++;
                wav64_play(menuSelect, 9);
            }
            menuOption = clamp(menuOption, 0, 2);

            if (pressed.a) {
                wav64_play(menuEnter, 10);
                switch(menuOption) {
                    case 0:
                        gameState = GAMESTATE_GAME;
                        xm64player_close(&xm);
                        while (mixer_ch_playing(0)) {}
                        xm64player_open(&xm, "rom:/amiga_64.xm64");
                        xm64player_play(&xm, 0);
                    break;
                    case 1:
                        languageCurrent++;
                        languageCurrent%=LANG_CNT;
                    break;
                    case 2:
                        currentMenu = GAME_MENU_CREDITS;
                    break;
                }
            }
        break;

        case GAME_MENU_CREDITS:
            if (pressed.a) {
                wav64_play(menuEnter, 10);
                currentMenu = GAME_MENU_MAIN;
            }
        break;
    }
}

void menuRender() {
    surface_t *disp = display_get();
    rdpq_attach_clear(disp, NULL);

    /* BG */
    rdpq_set_mode_fill(RGBA32(0x37, 0x94, 0x6e, 0xFF));
        rdpq_fill_rectangle(0, 0, display_get_width(), display_get_height()); 
        
    defaultModeStuff();

    /*rdpq_mode_filter(FILTER_BILINEAR);*/

    float cx = display_get_width() / 2;
    float cy = display_get_height() / 2;

    /* START OF RENDER BLOCK */
        int scr = ((int)floor(timer*32))%16;
        int bob = ((int)floor(sin(timer*4) * 8));
        rdpq_sprite_blit(bgGrid, cx-scr, cy-scr, &(rdpq_blitparms_t){
            .cx = bgGrid->width / 2,
            .cy = bgGrid->height / 2,
        });

        rdpq_sprite_blit(gameLogo, cx, 64 + bob, &(rdpq_blitparms_t){
            .cx = gameLogo->width / 2,
            .cy = gameLogo->height / 2,
        });

        char menuGameName[128];
        char copyright[256];
        sprintf(menuGameName, "%s", UI_text[TEXT_GAMETITLE][languageCurrent]);
        sprintf(copyright, "%s", UI_text[LEGAL_COPYRGHT][languageCurrent]);
        draw_text(FONT_FAIRFAX, cx-(utf8_len(menuGameName)*3), 120 + (bob/2), menuGameName);
        //draw_text(FONT_FAIRFAX, 32, 32, "Prototype,\nPress START to play.\n\n󱥁󱤧󱥐󱤂\n󱥄󱤭󱤉󱥀START󱦜");
        switch (currentMenu) {
            case GAME_MENU_MAIN:
                char menu0[64];
                char menu1[128];
                char menu2[64];
                sprintf(menu0, "  %s", UI_text[TEXT_STARTGAME][languageCurrent]);
                sprintf(menu1, "  %s -> %s", UI_text[TEXT_CURNTLANG][languageCurrent], UI_text[TEXT_CURNTLANG][(languageCurrent+1)%LANG_CNT]);
                sprintf(menu2, "  %s", UI_text[TEXT_OPCREDITS][languageCurrent]);
                switch(menuOption) {
                    case 0:
                        menu0[0] = '>';
                    break;

                    case 1:
                        menu1[0] = '>';
                    break;

                    case 2:
                        menu2[0] = '>';
                    break;
                }

                char string[256];
                sprintf(string, "%s\n%s\n%s\n", menu0, menu1, menu2);

                draw_text(FONT_FAIRFAX, cx-45, 140 + (bob/5), string);
                
                renderScore();
            break;

            case GAME_MENU_CREDITS:
                //renderScore();
                defaultModeStuff();

                rdpq_sprite_blit(gamePause_ditherPattern, cx+frameGM, cy, &(rdpq_blitparms_t){
                    .cx = gamePause_ditherPattern->width / 2,
                    .cy = gamePause_ditherPattern->height / 2,
                });

                char   digiSpace[256];
                char  candiedCat[256];
                char bigtimeGoat[256];
                char doneButton[64];
                sprintf(doneButton, "> %s", UI_text[UI_BUTTON_DONE][languageCurrent]);
                
                char allText[1024];
                sprintf(digiSpace, "%s", UI_text[CREDITS_LDCODE][languageCurrent]);
                sprintf(candiedCat, "%s", UI_text[CREDITS_LDMUSI][languageCurrent]);
                sprintf(bigtimeGoat, "%s", UI_text[CREDITS_LDGBRS][languageCurrent]);

                sprintf(allText, "%s\n\n%s\n\n%s", digiSpace, candiedCat, bigtimeGoat);

                draw_text(FONT_FAIRFAX, cx-128, 48, allText);
                draw_text(FONT_FAIRFAX, (cx)-128, (cy*2)-32, copyright);

                draw_text(FONT_FAIRFAX, (cx)-(utf8_len(doneButton)*3), (cy*2)-64, doneButton);

                frameGM = !frameGM;
            break;
        }
    /* END OF RENDER BLOCK   */

    rdpq_detach_show();
}

int main()
{
    debug_init_isviewer();
    debug_init_usblog();

    const resolution_t RES = {320, 240, true};
    display_init(RES, DEPTH_16_BPP, 3, GAMMA_NONE, FILTERS_RESAMPLE);
    dfs_init(DFS_DEFAULT_LOCATION);
    rdpq_init();
    joypad_init();

    /* Load font */
    fairfax = rdpq_font_load("rom:/Fairfax.font64");

    rdpq_text_register_font(FONT_FAIRFAX, fairfax);

    /* Logo */
    gameLogo = sprite_load("rom:/logo.sprite");
    bgGrid = sprite_load("rom:/bgGrid.sprite");

    /* Pause */
    gamePause_ditherPattern = sprite_load("rom:/pausePattern.sprite");

    /* Load the test orb and some generals */
    orb_sprite = sprite_load("rom:/testOrb.sprite");
    playerHP_sprite = sprite_load("rom:/heart.sprite");
    shadow_sprite = sprite_load("rom:/shadow.sprite");
    cakeSprite = sprite_load("rom:/cake.sprite");

    /* powerup */
    powerupsSprite[0] = sprite_load("rom:/powerUp1.sprite");
    powerupsSprite[1] = sprite_load("rom:/powerUp2.sprite");

    /* Aiming ret. */
    aim_sprite[0] = sprite_load("rom:/crossHaire.sprite");
    aim_sprite[1] = sprite_load("rom:/crossHaireRepair.sprite");

    /* load the wall and its damage frames */
    wall_sprite[0] = sprite_load("rom:/wallPanel1.sprite");
    wall_sprite[1] = sprite_load("rom:/wallPanel2.sprite");
    wall_sprite[2] = sprite_load("rom:/wallPanel3.sprite");
    wall_sprite[3] = sprite_load("rom:/wallPanel4.sprite");

    /* Player */
    playerGuy[0] = sprite_load("rom:/lilGuy1.sprite");
    playerGuy[1] = sprite_load("rom:/lilGuy2.sprite");

    playerLife[0]= sprite_load("rom:/gayTwink1.sprite");
    playerLife[1]= sprite_load("rom:/gayTwink2.sprite");

    fyrBall[0] =   sprite_load("rom:/fyr1.sprite");
    fyrBall[1] =   sprite_load("rom:/fyr2.sprite");
    fyrBall[2] =   sprite_load("rom:/fyr3.sprite");
    fyrBall[3] =   sprite_load("rom:/fyr4.sprite");

    healingOrb =   sprite_load("rom:/healBall.sprite");

    /* enemies */
    kin[0] = sprite_load("rom:/kin1.sprite");
    kin[1] = sprite_load("rom:/kin2.sprite");

    oko[0] = sprite_load("rom:/looker1.sprite");
    oko[1] = sprite_load("rom:/looker2.sprite");

    lin[0] = sprite_load("rom:/wiggler1.sprite");
    lin[1] = sprite_load("rom:/wiggler2.sprite");

    initAudio();
    startGame();

    last_ticks = timer_ticks();

    while (1)
    {
        audioUpdate();
        switch (gameState) {
            case GAMESTATE_MENU:
                menuUpdate();
                menuRender();
            break;
            case GAMESTATE_GAME:
                update();
                render();

                if ((player_lives == 0)&&(player_hp == 0)) {
                    startGame();
                    initMenu();
                    gameState = 0;
                    currentMenu = GAME_MENU_GAMEOVR;
                }
            break;
        }
        
        deltaTimeCalc();
        delta_time = delta_time_unscaled * delta_time_scale;
        timer += delta_time;
    }
}

/* Renders the score, same position no matter the screen */

void renderScore() {
    /*
    char menu0[64];
        char menu1[128];
        sprintf(menu0, "  %s", UI_text[TEXT_STARTGAME][languageCurrent]);
        sprintf(menu1, "  %s -> %s", UI_text[TEXT_CURNTLANG][languageCurrent], UI_text[TEXT_CURNTLANG][(languageCurrent+1)%LANG_CNT]);
        switch(menuOption) {
            case 0:
                menu0[0] = '>';
            break;

            case 1:
                menu1[0] = '>';
            break;
        }

        char string[256];
        sprintf(string, "%s\n%s\n", menu0, menu1);

        draw_text(FONT_FAIRFAX, cx-45, 140 + (bob/5), string);
    */

    //float cx = display_get_width() / 2;
    float sy = display_get_height();

    char scoreTXT[128];
    sprintf(scoreTXT, "%s %llu", UI_text[TEXT_SCORECURR][languageCurrent], score);
    if (gameTimer != 0) {
        char timeTXT[128];
        char timeTXT_CHR[64];
        format_time(gameTimer, timeTXT_CHR, 64);
        sprintf(timeTXT, "%s %s", UI_text[TEXT_TIMECNTER][languageCurrent], timeTXT_CHR);
        draw_text(FONT_FAIRFAX, 32, sy-48, timeTXT);
    }
    draw_text(FONT_FAIRFAX, 32, sy-32, scoreTXT);
}