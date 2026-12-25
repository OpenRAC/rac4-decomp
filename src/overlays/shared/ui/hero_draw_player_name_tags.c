/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad0[0x18];
    f32 z;
    u8 pad1C[0xA0];
    s16 fBC;
    u8 padBE[0x22];
    vu0_q fE0;
    u8 padF0[0x10];
} Moby;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerCalls;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
} Vehicle;

struct Player {
    u8 pad0[0x14];
    PlayerCalls *calls;
    u8 pad18[0x88];
    vu0_q position;
    u8 padB0[0x194C];
    Moby *f19FC;
    u8 pad1A00[0x20];
    f32 f1A20;
    u8 pad1A24[0xBA8];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    s32 f25D8;
    u8 pad25DC[0x86];
    u8 f2662;
    u8 pad2663[0xA];
    u8 f266D;
    u8 pad266E[0x7B2];
    f32 f2E20;
    u8 pad2E24[0x70];
    Moby *f2E94;
    u8 pad2E98[0x58];
    Moby *f2EF0;
    Vehicle *f2EF4;
    u8 pad2EF8[0x18];
    s32 f2F10;
    s32 f2F14;
    s32 f2F18;
};

typedef struct {
    vu0_q position;
    u8 pad10[0x380];
    vu0_q front;
    u8 pad3A0[0xD0];
} Camera;

typedef struct {
    char names[10][0x10];
    u8 tags[10][8];
    u8 padF0[0xBE];
    u8 f1AE;
} Match;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

typedef struct {
    u8 pad0[0x31];
    u8 f31;
    u8 f32;
    u8 pad33;
    s8 f34;
} Rules;

s32 D_00223158 = 0;
s32 D_0022053C = 0;
f32 D_00220538 = 0.0f;
extern s32 game_frame_count;
extern Moby *moby_array;
extern Moby *D_00222470;
extern s32 current_view;
extern s32 font_current;
extern Match *match_setup;
extern Rules *match_rules;
extern Player *hero_by_player[];
extern Options D_00171D38;
extern Camera mp_players[];
extern s32 screen_info[];
extern Moby *D_0023EB58[];
extern u8 D_003469B8[][10];
extern char D_00220540[];
extern s32 D_00222250[2];

extern Player *func_005112C8(void *);
extern void func_00454350(s32);
extern s32 func_L00_006F3958(Player *);
extern vu0_q func_L00_005AB750(vu0_q);
extern s32 func_00512748(Player *);
extern s32 func_L00_006F5628(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void font_draw_centered(s32, s32, u64, char *, s32);
extern u32 libc_snprintf(char *, u32, const char *, ...);
extern char *libc_strncpy(char *, const char *, s32);

/* Returns whether a player stands on the other side of the height that splits the level. */
static __inline__ s32 is_apart(s32 below, Player *player) {
    s32 under = vec_z(player->position) < D_00220538;

    return below ^ under;
}

/* Returns whether two points are farther apart than the root of a limit. */
static __inline__ s32 is_farther(const vu0_q *a, vu0_q b, f32 limit) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(*a, b);

    saved[0] = vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones());
    return limit < vu0_read_x(saved[0]);
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Returns a vector of the same direction with length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Takes the height that splits the level from its object of class 0x1C57, 10 above it. */
static __inline__ void find_height(void) {
    Moby *moby;

    D_00220538 = 1.0f;
    for (moby = moby_array;; moby++) {
        if (moby >= D_00222470 || moby->fBC == 0x1C57) {
            /* FAKEMATCH: the compiler threads this test away; it tells the end of the list from a find. */
            if (moby < D_00222470) {
                D_00220538 = *(f32 *)((u8 *)moby + 0x18) + 10.0f;
            }
            break;
        }
    }
}

/* Draws the names and tags of the other players that are on the screen and in sight. */
void hero_draw_player_name_tags(void *moby) {
    Player *viewer = func_005112C8(moby);
    s32 below;
    s32 font;
    s32 i;

    if (D_00223158 != game_frame_count) {
        D_00223158 = game_frame_count;
        D_0022053C = (D_0022053C + 1) & 3;
    }
    if (viewer == NULL) {
        return;
    }
    if (D_00220538 == 0.0f) {
        find_height();
    }
    below = vu0_lane_z(viewer->position) < D_00220538;
    if (viewer->f266D == 0) {
        return;
    }
    if (viewer->calls->f4C(viewer) != current_view) {
        return;
    }
    font = font_current;
    func_00454350(0);
    if (match_setup != NULL && match_setup->f1AE == 0) {
        return;
    }
    for (i = 0; i < 10; i++) {
        Player *other = hero_by_player[i];
        Point position;
        vu0_q direction;
        s32 check;
        Options *options;
        s32 x;
        s32 y;
        s32 color;

        if (other == NULL || other == viewer) {
            continue;
        }
        if ((u8)is_apart(below, other)) {
            continue;
        }
        if (other->f25D4 == 0x14 && other->f2662 != 0) {
            continue;
        }
        if (other->f25CC == 0x76) {
            continue;
        }
        if (other->f25D8 == 0x76 && other->f25CC == 0x99) {
            continue;
        }
        position.q = other->position;
        direction = vu0_resize_late(&other->f2EF0->fE0, 1.75f);
        check = 1;
        position.q = vu0_add_xyz(position.q, direction);
        options = &D_00171D38;
        if (options->fA8[viewer->f2F10] == 0
                ? viewer->f2E94 == hero_by_player[i]->f2EF0
                : viewer->f19FC == hero_by_player[i]->f2EF0 && viewer->f1A20 > 0.7f) {
            check = 0;
        } else {
            f32 limit;

            other = hero_by_player[i];
            if (other->f25D4 == 3) {
                continue;
            }
            if (viewer->f2F14 != other->f2F14 && match_rules->f31 == 0 && !(other->f2E20 <= 0.0f)) {
                s32 state = other->f25CC;

                if (state != 0x39 && state != 0x68 && state != 0x6A && state != 0x76 && state != 0x7A &&
                    state != 0x7B && state != 0x7E && state != 0x7F && state != 0x94 && state != 0x99 &&
                    !func_L00_006F3958(other)) {
                    continue;
                }
            }
            limit = 1225.0f;
            if (match_rules->f31 == 2) {
                limit = 676.0f;
            }
            if ((u8)is_farther(&mp_players[current_view].position, position.q, limit)) {
                continue;
            }
        }
        {
            vu0_q lanes;

            direction = vu0_sub_xyz(position.q, mp_players[current_view].position);
            direction = unit(direction);
            if (dot(direction, *(vu0_q *)((u8 *)&mp_players[current_view] + 0x390)) < 0.5f) {
                continue;
            }
            lanes = func_L00_005AB750(position.q);
            x = (vec_x(lanes) - (f32)screen_info[4]) * 0.0625f;
            y = (vec_y(lanes) - (f32)screen_info[5]) * 0.0625f;
        }
        if (x > screen_info[6] + 0x40 || x < -0x40 || y > screen_info[7] + 0x40 || y < -0x40) {
            continue;
        }
        color = func_L00_006F5628(func_00512748(hero_by_player[i]));
        if (D_0022053C == (i & 3)) {
            s32 visible = 1;

            if (check && coll_test_line(&mp_players[current_view].position, &position.q, 0x82, 0, 0)) {
                Moby *hit = D_0023EB58[0];

                visible = 0;
                if (hit != NULL) {
                    Vehicle *vehicle = hero_by_player[i]->f2EF4;

                    if (vehicle != NULL && vehicle->f2B0 != NULL) {
                        visible = hit == vehicle->f2B0;
                    }
                }
            }
            D_003469B8[current_view][i] = visible;
        }
        if (D_003469B8[current_view][i] == 0) {
            continue;
        }
        if (hero_by_player[i]->f2E20 <= 0.0f || hero_by_player[i]->f25CC == 0x39 || hero_by_player[i]->f25CC == 0x99 ||
            hero_by_player[i]->f25CC == 0x94) {
            color = color_mix(color, 0x80002000, 0.5f);
        }
        if (match_rules->f32 != 0 && match_rules->f34 != 0 && hero_by_player[i]->f2F14 == 1) {
            continue;
        }
        {
            char text[32];

            if (match_setup->tags[i][0] != 0) {
                libc_snprintf(text, 0x17, D_00220540, match_setup->names[i], match_setup->tags[i]);
            } else {
                libc_strncpy(text, match_setup->names[i], 0xF);
            }
            text[0x18] = 0;
            gs_set_register_cached(D_00222250, 0x42, 0x8000000044UL, 0);
            if (hero_by_player[i]->f2F18 == 5) {
                font_draw_centered(x - 0xC, y - 0xF, 0x80000000UL, text, -1);
                font_draw_centered(x - 0xD, y - 0x10, color, text, -1);
            } else if (hero_by_player[i]->f2F18 == 6) {
                font_draw_centered(x + 0xC, y + 9, 0x80000000UL, text, -1);
                font_draw_centered(x + 0xB, y + 8, color, text, -1);
            } else {
                font_draw_centered(x, y - 3, 0x80000000UL, text, -1);
                font_draw_centered(x - 1, y - 4, color, text, -1);
            }
            gs_set_register_cached(D_00222250, 0x47, 0x5360B, 0);
        }
    }
    func_00454350(font);
}
