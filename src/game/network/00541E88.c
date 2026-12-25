/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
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
    void *x4;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *x2F28;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern Clock local_heroes;
extern Profile online_session_state;
extern s32 *hero_count_ptr;
extern u8 *match_setup;
extern s32 D_0021EE54;
extern u8 D_00171D38[];
extern Rec D_002121A0[];
extern u8 D_002124F0[];

extern s32 func_00526470(void *);
extern void copy_aligned(void *, const void *, s32);
extern Player *local_hero_get(s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void dme_update(void);
extern void func_0015C760(void);

/* Counts two timers up or down, never below zero. When one passes its limit, copies each player's profile and the
 * settings to their buffers, points at the copies, and then runs the four calls that use them. The body stands in do { } while (0): it gives the counted uses that the
 * order of the saved registers needs. */
void func_00541E88(void) {
    Clock *hero;
    s32 i;
    Player *p;
    Link *link;

    hero = &local_heroes;
    if (*hero_count_ptr > 0) {
        do {
            if (func_00526470(hero) == 0) {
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
                D_0021EE54 = 1;
                D_00171D38[5] = 0;
                for (i = 0; i < *hero_count_ptr; i++) {
                    p = local_hero_get(i);
                    if (p != 0 && (link = p->x2F28) != 0 && link->x4 != 0) {
                        copy_aligned(&D_002121A0[i], link->x4, 0xC0);
                    }
                }
                copy_aligned(D_002124F0, match_setup, 0x1C4);
                match_setup = D_002124F0;
                func_0015C750(online_session_state.f10);
                func_0015B370();
                dme_update();
                func_0015C760();
                online_session_state.x250 = online_session_state.x258 = 1;
                for (i = 0; i < *hero_count_ptr; i++) {
                    p = local_hero_get(i);
                    if (p != 0 && (link = p->x2F28) != 0) {
                        link->x4 = &D_002121A0[i];
                    }
                }
            }
        } while (0);
    }
}
