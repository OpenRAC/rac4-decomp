/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 group;
    u8 pad22[0x30 - 0x22];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    u8 pad0[0xB0];
    vu0_q fB0;
    u8 padC0[0x2EC - 0xC0];
    Moby *f2EC;
    s32 f2F0;
} Hero;

typedef struct {
    f32 (*f0)(Moby *);
} Hook;

extern Moby *moby_list;
extern s32 D_00222760;
extern s16 *D_00288AA0[];
extern Hero *D_00362AB8[];

extern void *libc_memset(void *, s32, s32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern f32 angle_distance(f32, f32);
extern void func_0046C6B0(Moby *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_L01_005264B8(s32);
extern s32 func_L01_00526688(s32);
extern void func_L01_0058A700(Moby *, s32);
extern s32 func_L01_0058A760(Moby *);
extern void func_L01_00595F50(Moby *, s32);
extern void func_L08_004A15F0(Moby *);
extern void func_L08_004B8E48(Moby *);
extern void func_L08_004CE5F0(Moby *);
extern s32 func_L08_004CE6C8(Moby *);

/* Whether the object is new in its state. */
static inline s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the players still have to be moved. */
static inline s32 first_move(Moby *moby) {
    if (!(moby->fBE & 0x20)) {
        moby->fBE |= 0x20;
        return 1;
    }
    return 0;
}

/* Whether no member of the object's group has gone past its first two states. */
static inline s32 group_ready(Moby *moby) {
    s32 ready = 1;
    s16 *p;

    for (p = D_00288AA0[moby->group];
         (moby->group & 0xFF) != 0xFF && moby->group <= D_00222760 && p != 0 && (p[-1] >= 0 || p == D_00288AA0[moby->group]);
         p++) {
        Moby *member = &moby_list[*p & 0x7FFF];

        if (member == 0) {
            break;
        }
        if (member->state >= 2) {
            ready = 0;
            break;
        }
    }
    return ready;
}

/* Sets the first three lanes of a vector to a point at height 0. */
static inline void set_flat(vu0_q *v, f32 x, f32 y) {
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

/* Moves a point. */
static inline void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Sets the height of a point. */
static inline void set_height(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Updates a chain of platforms: waits for the first one, runs its camera, and puts every player who stands on a
 * platform with neighbours down beside it, on the side that has none.
 * place is read before it is set, as on the disc: only its w is left. */
void func_L08_004CDF00(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        if (first(moby)) {
            if (func_L01_0058A760(moby)) {
                if (vars->f8 != -1) {
                    func_L08_004A15F0(&moby_list[vars->f8]);
                }
                func_0046C6B0(moby);
            } else {
                moby->f30 = 0xFF;
                vars->f1C = 0;
                vars->f20 = 0;
                vars->f28 = 0;
            }
        } else {
            if (func_0046DD08(moby_list[vars->f0].fBC, 5, 0x10) != 0) {
                func_00474368(moby, 1, -1);
            } else {
                func_00474368(moby, 4, -1);
            }
        }
        break;
    case 1: {
        Hook *hook = func_0046DD08(moby_list[vars->f0].fBC, 5, 0x10);

        if (hook->f0(&moby_list[vars->f0]) >= 1.0f) {
            s32 ready = group_ready(moby);

            func_L01_0058A700(moby, 1);
            if (ready) {
                func_00474368(moby, 3, -1);
            } else {
                func_00474368(moby, 2, -1);
            }
        }
        break;
    }
    case 2:
        if (first(moby)) {
            vars->f18 = 25;
            func_L08_004CE5F0(moby);
        }
        if (func_00453CE8(&vars->f18)) {
            if (func_L08_004CE6C8(moby)) {
                func_L08_004B8E48(&moby_list[vars->fC]);
                func_00474368(moby, 4, -1);
            }
        }
        break;
    case 3:
        if (first(moby)) {
            vars->f18 = 25;
            func_L08_004CE5F0(moby);
            func_L01_005264B8(vars->f10);
            func_L01_00595F50(moby, 0);
        }
        if (func_L01_00526688(vars->f10)) {
            if (first_move(moby)) {
                Hero *hero;
                s32 j;

                for (j = 0, hero = D_00362AB8[0]; j < 10; hero = D_00362AB8[++j]) {
                    if (hero != 0) {
                        Moby *at = &moby_list[vars->f8];
                        Moby *links[3];

                        libc_memset(links, 0, sizeof(links));
                        while (at != 0) {
                            Vars *av = at->vars;

                            links[0] = av->f0 != -1 ? &moby_list[av->f0] : 0;
                            links[1] = av->f4 != -1 ? &moby_list[av->f4] : links[1];
                            links[2] = av->f8 != -1 ? &moby_list[av->f8] : links[2];
                            if (hero->f2F0 >= 2 && hero->f2EC == at) {
                                u8 taken[4];
                                s32 i;
                                s32 side;

                                libc_memset(taken, 0, sizeof(taken));
                                for (i = 0; i < 3; i++) {
                                    if (links[i] != 0) {
                                        for (side = 0; side < 4; side++) {
                                            f32 angle = func_00454208(vec_x(links[i]->pos) - vec_x(at->pos),
                                                                      vec_y(links[i]->pos) - vec_y(at->pos));

                                            if (angle_distance(angle, side * 90.0f * 0.017453292f) < 0.7853982f) {
                                                taken[side] = 1;
                                                break;
                                            }
                                        }
                                    }
                                }
                                for (i = 0; i < 4; i++) {
                                    if (taken[i] == 0) {
                                        f32 pair[2];
                                        vu0_q place;
                                        s32 vf15;

                                        vu0_sin_cos(i * 90.0f * 0.017453292f, pair, vf15);
                                        set_flat(&place, pair[1] * 3.0f, pair[0] * 3.0f);
                                        add_to(&place, at->pos);
                                        at = 0;
                                        set_height(&place, collision_ground_height(place, 2, 3.0f, 32.0f, 0));
                                        hero_teleport(hero, &place, &hero->fB0, -1, 1, 1, 0, 1);
                                        links[0] = 0;
                                        break;
                                    }
                                }
                            }
                            links[1] = at;
                            at = links[0];
                            links[2] = 0;
                        }
                    }
                }
            }
            if (func_00453CE8(&vars->f18)) {
                if (func_L08_004CE6C8(moby)) {
                    func_L08_004B8E48(&moby_list[vars->fC]);
                    func_00474368(moby, 4, -1);
                }
            }
        }
        break;
    }
}
