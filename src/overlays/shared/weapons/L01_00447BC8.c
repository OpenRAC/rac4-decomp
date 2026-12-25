/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x24];
    f32 f24;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x30];
    Moby *target;
    u8 pad34[6];
    s16 f3A;
    u8 pad3C[4];
    u8 f40;
    u8 f41;
    u8 pad42;
    u8 f43;
    s16 f44;
    s16 f46;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    f32 f60;
    s32 f64;
    s32 f68;
    Moby *f6C;
    vu0_q speed;
    vu0_q pull;
    vu0_q last;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x3A];
    f32 size;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    vu0_q angles;
};

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad00[0x18];
    u8 kind;
    u8 count;
    u16 source;
    u8 pad1C[0x14];
} Damage;

extern s32 timer_tick_short(s16 *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 func_00510CA8(Moby *);
extern s32 func_0046C590(void *, s32);
extern s32 func_L00_005E8130(Moby *);
extern void func_L01_004472B8(Moby *, vu0_q, s32);
extern void func_L01_00446DF8(Moby *, vu0_q, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Moby *func_L01_0043FFE8(Moby *, Moby *, vu0_q, f32, s32);
extern void func_L01_00447B38(vu0_q, f32, s32);
extern void func_L01_004483F8(Moby *);
extern void func_00421E00(Moby *, Vars *, void (*)(Moby *), s32, vu0_q, s32, s32, s32, s32);
extern s32 func_00472818(Moby *);
extern void func_00422130(Moby *, Vars *, s16, s32, s32);
extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void func_L01_004476C8(Moby *);
extern f32 rand_range(f32, f32);
extern void func_L01_004470B8(Moby *);
extern void func_L01_00446AA0(Moby *);
extern s32 tracked_moby_remove(s32);
extern void func_L01_00446AC0(Moby *);

extern s32 game_frame_count;
extern s32 D_0021E824;
extern Moby *moby_array;
extern Moby *coll_hit_moby[];
extern vu0_q D_00242360;
extern vu0_q coll_normal;

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f
        || vec_z(p) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* Marks the state of a moby as entered. Returns 1 the first time. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Whether the shot flies through a moby. */
static __inline__ s32 is_ignored(Moby *moby) {
    s32 ignored = 0;

    if (moby->kind == 0x20E3 || moby->kind == 0x2094 || moby->kind == 0x20AB) {
        ignored = 1;
    }
    return (u8)ignored;
}

/* Moves a shot by a frame, and its speed by the pull. */
static __inline__ void step(Moby *moby) {
    Vars *vars = moby->vars;

    vars->last = moby->position;
    vars->speed = vu0_sub_xyz(vars->speed, vu0_scale_xyz(vars->pull, vu0_lit_x(0.0027777778f)));
    moby->position = vu0_add_xyz(moby->position, vars->speed);
}

/* A tenth of the up axis of a moby. */
static __inline__ vu0_q bit_of_up(const vu0_q *basis) {
    return vu0_scale_xyz(basis[2], vu0_lit_x(0.1f));
}

/* Whether the shot can bite into what it has hit. */
static __inline__ s32 is_solid(s32 ground, Moby *hit) {
    s32 solid = 0;

    if (ground || (hit != 0 && func_L00_005E8130(hit))) {
        solid = 1;
    }
    return (u8)solid;
}

/* The shot flies, sticks to a moby or to the ground, grows weaker there and fades. */
void func_L01_00447BC8(Moby *moby) {
    Vars *vars = moby->vars;

    timer_tick_short(&vars->f46);
    switch (moby->state) {
    case 0:
        vars->f43 = rand_int(10, 18);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (is_outside(moby->position)) {
            moby->flags |= 1;
            moby->f31 = 0;
            moby_set_state(moby, 8, -1);
            break;
        }
        if (((moby - moby_array + game_frame_count) & 1) == 0) {
            Point from, to;
            vu0_q normal;
            s32 ground = 0;
            Moby *hit;

            from.q = vu0_sub_xyz(moby->position, vu0_scale_xyz(vars->speed, vu0_lit_x(0.2f)));
            to.q = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->speed, vu0_lit_x(2.2f)));
            if (coll_test_line(&from.q, &to.q, 2, moby, 0)) {
                vu0_q bit = vu0_scale_xyz(vars->speed, vu0_lit_x(0.1f));

                to.q = vu0_add_xyz(D_00242360, bit);
                ground = 1;
            }
            hit = 0;
            if (coll_test_line(&from.q, &to.q, 1, moby, 0)) {
                hit = coll_hit_moby[0];
            }
            if (ground || hit != 0) {
                vu0_q up;

                normal = coll_normal;
                vu0_normalize(&normal);
                up = normal;
                hit = coll_hit_moby[0];
                if (hit != 0 && !is_ignored(hit) && !func_00510CA8(hit)
                    && (u32)(func_0046C590(hit, 0x70000000) - 1) < 63) {
                    vars->target = hit;
                    moby_set_state(moby, 2, -1);
                    break;
                }
                if (is_solid(ground, hit)) {
                    if (moby->size / moby->class->f24 <= 0.9f) {
                        moby_set_state(moby, 5, -1);
                    } else {
                        func_L01_004472B8(moby, up, 0);
                    }
                }
                if (moby->state != 1) {
                    moby->position = D_00242360;
                    func_L01_00446DF8(moby, up, 0);
                    if (moby->state == 8) {
                        sound_play_moby(0, 0, moby);
                        func_L01_0043FFE8(moby, vars->f6C, up, vars->f60, vars->f68);
                    }
                    break;
                }
            }
        }
        step(moby);
        func_L01_00447B38(moby->position, vars->f4C, vars->f43);
        break;
    case 2:
        func_00421E00(moby, vars, func_L01_004483F8, 240, vars->last, 1, 3, 7, 0);
        break;
    case 3:
        if (func_00472818(vars->target)) {
            vars->speed = vu0_scale_xyz(vars->pull, vu0_lit_x(-0.016666668f));
            moby_set_state(moby, 1, -1);
            break;
        }
        func_00422130(moby, vars, 240, 7, 0);
        if (D_0021E824 != 1) {
            s32 turn = (vars->f3A + 60) % 120;

            if (turn == 1) {
                Damage damage;

                func_004742B0(&damage, moby, 0x8801, vu0_zero_r(), vars->f60 * 0.5f);
                damage.kind = 9;
                damage.count = 1;
                damage.source = moby->kind;
                moby_damage_queue(vars->target, &damage);
            }
        }
        vars->f40 = 3;
        break;
    case 4:
        func_L01_004476C8(moby);
        if (timer_tick_short(&vars->f44)) {
            func_L01_00446AA0(moby);
        }
        break;
    case 5: {
        Point from, to;
        s32 hit;

        from.q = vu0_add_xyz(moby->position, bit_of_up(moby->basis));
        to.q = vu0_sub_xyz(moby->position, bit_of_up(moby->basis));
        hit = coll_test_line(&from.q, &to.q, 1, moby, 0);
        if ((!hit && vars->target != 0)
            || (hit && vars->target != 0
                && (coll_hit_moby[0] == 0 || coll_hit_moby[0]->state == 0xFE || coll_hit_moby[0]->state == 0xFD))
            || timer_tick_short(&vars->f44)) {
            func_L01_00446AA0(moby);
        }
        break;
    }
    case 6:
        if (enter_state(moby)) {
            Vars *own = moby->vars;

            own->f48 = rand_range(1.0025f, 1.0032f);
            own->f50 = rand_range(0.00001f, 0.000025f);
            vars->f54 = moby->size;
        }
        if (moby->size / moby->class->f24 < 0.85f) {
            moby_set_state(moby, 5, -1);
        } else {
            func_L01_004470B8(moby);
        }
        if (timer_tick_short(&vars->f44)) {
            func_L01_00446AA0(moby);
        }
        break;
    case 7:
        if (enter_state(moby)) {
            vars->f41 = rand_int(1, 3);
            if (vars->target != 0) {
                tracked_moby_remove(vars->f64);
            }
        }
        if (vars->target != 0) {
            func_00422130(moby, vars, -1, 7, 0);
            if (func_00472818(vars->target)) {
                vars->f41 *= 2.0f;
            }
        }
        moby->alpha -= vars->f41;
        moby->size *= 0.997f;
        step(moby);
        if (moby->alpha == 0 || moby->alpha > 0x7F) {
            moby->alpha = 0;
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        func_L01_00446AC0(moby);
        break;
    }
}
