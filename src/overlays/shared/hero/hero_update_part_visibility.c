#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

void hero_held_weapon_attach(void *, s32);
s32 func_L00_006D10E0(void *);
void vehicle_disable_occlusion_for_view(void);
extern s32 is_multiplayer;
extern s32 *hero_count_ptr;
extern s32 current_view;
extern s32 game_state;
extern void *mp_players[];
extern u8 hero_list[];
extern u8 D_171DE0[];

#define S32(p, o) (*(s32 *)((p) + (o)))
#define PTR(p, o) (*(u8 **)((p) + (o)))
#define FL(q) (*(u16 *)((q) + 0x34))

/* Per-player update: sets or clears visibility flags on each player's parts. */
void hero_update_part_visibility(void) {
    s32 i;
    u8 *hero;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 hidden;
    s32 k;
    s32 v;
    s32 x;
    s16 t;
    s32 *base;
    u8 *q;
    u8 *e;

    for (i = 0; i < *hero_count_ptr; i++) {
        {
            hero = hero_list + i * 0x31F0;
            if (hero != 0) {
                a = 0;
                if (*(s16 *)(hero + 0x3A2) != 0 ||
                    (hero[0x2662] != 0 && (S32(hero, 0x25CC) == 1 || S32(hero, 0x25CC) == 0x1D))) {
                    a = 1;
                }
                b = 0;
                if (D_171DE0[S32(hero, 0x2F10)] == 1) {
                    v = S32(hero, 0x25CC);
                    x = 0;
                    if (v == 1 || v == 0x1D || hero[0x2ECE] != 0 || hero[0x2ED0] != 0) {
                        x = 1;
                    }
                    if (x == 1) {
                        b = 1;
                    } else {
                        b = 0;
                    }
                }
                c = 0;
                d = func_L00_006D10E0(hero) == 2;
                if (hero[0x2ED6] != 0 || S32(hero, 0x25D4) == 0x14 || S32(hero, 0x25CC) == 0x7A) {
                    if (hero[0x2662] != 0) {
                        c = 1;
                    } else {
                        c = 0;
                    }
                }
                if (is_multiplayer != 1) {
                    base = (s32 *)((u32)mp_players + S32(hero, 0x2F10) * 0x470);
                    t = *(s16 *)(base[0x50 / 4] + 0x86);
                    if (t == 0x17 || t == 0x13) {
                        d = 0;
                    }
                }
                hidden = 0;
                if ((d || a || b || c) && i == current_view) {
                    hidden = 1;
                    FL(PTR(hero, 0x634)) |= 1;
                    for (k = 0; k < 6; k++) {
                        if (k == 0) {
                            continue;
                        }
                        q = PTR(hero + k * 0x50, 0x22F0);
                        if (q != 0) {
                            FL(q) |= 1;
                        }
                        q = PTR(hero + k * 0x50, 0x22F4);
                        if (q != 0) {
                            FL(q) |= 1;
                        }
                    }
                    if (S32(hero, 0x2318) == 1 && (q = PTR(hero, 0x22F0)) != 0 &&
                        game_state == 0 && q[0x20] != 0) {
                        FL(q) &= 0xFFBE;
                    }
                    hero_held_weapon_attach(hero, 1);
                    if (S32(hero, 0x25CC) == 0x1D && S32(hero, 0x2318) == 5) {
                        FL(PTR(hero, 0x22F0)) |= 1;
                    }
                }
                if (!hidden) {
                    if (S32(hero, 0x25CC) != 0x31 && c == 0) {
                        FL(PTR(hero, 0x634)) &= 0xFFFE;
                        for (k = 0; k < 6; k++) {
                            q = PTR(hero + k * 0x50, 0x22F0);
                            if (q != 0) {
                                FL(q) &= 0xFFFE;
                            }
                            q = PTR(hero + k * 0x50, 0x22F4);
                            if (q != 0) {
                                FL(q) &= 0xFFFE;
                            }
                        }
                        hero_held_weapon_attach(hero, 0);
                    }
                    if (S32(hero, 0x2EE8) != 0 && S32(hero, 0x2318) == 1) {
                        q = PTR(hero, 0x22F0);
                        if (q != 0) {
                            FL(q) |= 1;
                        }
                        q = PTR(hero, 0x22F4);
                        if (q != 0) {
                            FL(q) |= 1;
                        }
                    }
                    if ((hero[0x2668] != 0 && S32(hero, 0x2318) == 1) || hero[0x2663] != 0) {
                        e = PTR(hero, 0x22F0);
                        if (e != 0) {
                            FL(e) |= 0x41;
                        }
                    }
                }
            }
        }
    }
    vehicle_disable_occlusion_for_view();
}
