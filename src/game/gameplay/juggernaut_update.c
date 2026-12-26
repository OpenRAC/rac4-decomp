/* PAL donor: src/pal/game/gameplay/juggernaut_update.c at 8e231cec7c327fd25dfc1ca259a3ffe87f17ea50. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad0[0x250];
    u8 running;
    u8 pad251[7];
    s32 mode;
} Profile;

extern Profile online_session_state;

typedef struct {
    u8 pad000[0x64];
    s32 end_time;
    u8 pad068[0x51C - 0x68];
    f32 juggernaut_time[10];
} MatchStats;

extern s32 juggernaut_player;
extern s32 *hero_count_ptr;
extern u8 *hero_list[10];
typedef struct { u8 b[0x31F0]; } Hero;
extern Hero local_heroes[];
extern MatchStats match_stats;
extern void hero_make_juggernaut(u8 *);
extern void hero_end_juggernaut(u8 *);
extern void juggernaut_send_player(u8 *);
extern s32 hero_net_is_responsive(u8 *);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 rand_below(s32);
extern void message_request_once(s32, s32, s32);

/* Juggernaut mode: keeps the juggernaut player's setup, strips it from others, counts the
   juggernaut's time, and on the host picks a random living hero when there is none. */
void juggernaut_update(void) {
    u8 *hero;
    u8 *juggernaut;
    Hero *e;
    s32 i;
    s32 found;
    s32 k;

    if (juggernaut_player >= 0) {
        juggernaut = hero_list[juggernaut_player];
        if (juggernaut != NULL) {
            if (*(s32 *)(juggernaut + 0x2F14) != 1 || *(f32 *)(juggernaut + 0x2F24) != 200.0f) {
                hero_make_juggernaut(juggernaut);
            }
            e = local_heroes;
            for (i = 0; i < *hero_count_ptr;) {
                if ((u8 *)e == juggernaut) {
                    message_request_once(0x2F6E, 0x64F, 2);
                } else {
                    message_request_once(0x2F71, 0x652, 2);
                }
                i++;
                e = &local_heroes[i];
            }
        }
    }
    for (i = 0; i < 10; i++) {
        u8 *p = hero_list[i];
        if (p != NULL && *(s32 *)(p + 0x2F10) != juggernaut_player
            && (*(s32 *)(p + 0x2F14) == 1 || *(f32 *)(p + 0x2F24) == 200.0f)) {
            hero_end_juggernaut(p);
        }
    }
    found = 0;
    for (k = 0; k < 10; k++) {
        u8 *q = hero_list[k];
        if (q != NULL && *(s32 *)(q + 0x2F14) == 1 && *(f32 *)(q + 0x2F24) == 200.0f) {
            Profile *net = &online_session_state;
            if (*(f32 *)(q + 0x2F60) < (f32)*(s16 *)((u8 *)net + 0x1608)
                || net->mode != 0) {
                found = 1;
                if (match_stats.end_time == 0) {
                    match_stats.juggernaut_time[k] += (1.0f / 60.0f);
                }
                break;
            }
        }
    }
    if (online_session_state.running == 0 || found) {
        return;
    }
    i = rand_below(10);
    hero = hero_list[i];
    if (hero == NULL || hero_net_is_responsive(hero) == 0 || *(f32 *)(hero + 0x2E20) <= 0.0f) {
        return;
    }
    {
        s32 t = *(s32 *)(hero + 0x25CC);
        if (t == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E
            || t == 0x7F || t == 0x94 || t == 0x99) {
            return;
        }
    }
    if (hero_vehicle_is_wrecked(hero) == 0) {
        juggernaut_send_player(hero);
    }
}
