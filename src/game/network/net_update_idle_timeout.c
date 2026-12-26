/* cflags: -ffast-math */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 client_index;
    u8 pad14[0x250 - 0x14];
    u8 x250;
    u8 pad251[0x258 - 0x251];
    s32 x258;
    u8 pad25C[0x1606 - 0x25C];
    s16 x1606;
    s16 x1608;
} Profile;

typedef struct {
    u8 pad0[0x2F60];
    f32 x2F60;
    f32 x2F64;
} Clock;

typedef struct {
    s32 x0;
    void *create_request;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *net_player;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern Clock local_heroes;
extern Profile online_session_state;
extern s32 *hero_count_ptr;
extern u8 *match_setup;
extern s32 net_idle_timeout_reached;
extern u8 game_settings[];
extern Rec local_player_create_requests[];
extern u8 local_match_setup[];

extern s32 hero_net_is_responsive(void *);
extern void copy_aligned(void *, const void *, s32);
extern Player *local_hero_get(s32);
extern void net_retained_client_set(s32);
extern void net_leave_game(void);
extern void dme_update(void);
extern void net_retained_client_clear(void);

/* Counts two timers up or down, never below zero. When one passes its limit, copies each player's profile and the
 * settings to their buffers, points at the copies, and then runs the four calls that use them. The body stands in do { } while (0): it gives the counted uses that the
 * order of the saved registers needs. */
void net_update_idle_timeout(void) {
    Clock *hero;
    s32 i;
    Player *p;
    Link *link;

    hero = &local_heroes;
    if (*hero_count_ptr > 0) {
        do {
            if (hero_net_is_responsive(hero) == 0) {
                hero->x2F64 += 0.016666668f;
                hero->x2F60 += 0.016666668f;
            } else {
                f32 hold = hero->x2F64 - 0.0016666668f;
                f32 tap = hero->x2F60 - 0.015000001f;

                hero->x2F64 = hold < 0.0f ? 0.0f : hold;
                hero->x2F60 = tap < 0.0f ? 0.0f : tap;
            }
            if (online_session_state.x1606 < hero->x2F64 || online_session_state.x1608 < hero->x2F60) {
                hero->x2F64 = 0;
                hero->x2F60 = 0;
                net_idle_timeout_reached = 1;
                game_settings[5] = 0;
                for (i = 0; i < *hero_count_ptr; i++) {
                    p = local_hero_get(i);
                    if (p != 0 && (link = p->net_player) != 0 && link->create_request != 0) {
                        copy_aligned(&local_player_create_requests[i], link->create_request, 0xC0);
                    }
                }
                copy_aligned(local_match_setup, match_setup, 0x1C4);
                match_setup = local_match_setup;
                net_retained_client_set(online_session_state.client_index);
                net_leave_game();
                dme_update();
                net_retained_client_clear();
                online_session_state.x250 = online_session_state.x258 = 1;
                for (i = 0; i < *hero_count_ptr; i++) {
                    p = local_hero_get(i);
                    if (p != 0 && (link = p->net_player) != 0) {
                        link->create_request = &local_player_create_requests[i];
                    }
                }
            }
        } while (0);
    }
}
