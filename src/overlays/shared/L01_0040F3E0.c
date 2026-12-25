/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
    s32 owner;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Player;

/* The class of an object. */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x46 - 0x14];
    u8 f46;
} Class;

/* The state of a shot. */
typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    Moby *f30;
    Moby *f34;
    u8 pad38[8];
    vu0_q f40;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    Player *f90;
    Moby *f94;
    u8 pad98;
    u8 f99;
    u8 pad9A[2];
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x6A - 0x36];
    u16 f6A;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xB8 - 0xB0];
    Moby *fB8;
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 fF4;
};

/* How a living object moves, and what it rides on. */
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x5C - 0x8];
    Moby *f5C;
} Motion;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Health;

/* An object of the network's table. */
typedef struct {
    u32 f0;
} Guber;

/* Handlers registered for a class of object. */
typedef struct {
    void (*f0)(s32);
} Hook;

/* What a sweep passes through. */
typedef struct {
    s32 f0[5];
} Options;

/* A moving sphere tested against the level, with what it hit. */
typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    Options *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
} Sweep;

/* What the last test of a line hit. */
typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Contact;

/* The entry of a weapon's upgrade. */
typedef struct {
    s32 f0[9];
    s16 f24;
    s16 f26;
    f32 f28;
    f32 f2C;
    s32 f30[2];
} Entry;

extern s32 D_0021E824;
extern u32 D_00220620;
extern u32 D_00220628;
extern Contact trace_result;
extern vu0_q D_00242360[];
extern vu0_q coll_normal;
extern Player *hero_pointers[];

extern void func_0041FB10(vu0_q, vu0_q, vu0_q, Player *, s32, f32, s32);
extern void func_00421800(Moby *, f32, f32);
extern void func_00421CC8(Moby *, Vars *, s16, s32, s32, s32, s32);
extern void func_00422130(Moby *, Vars *, s16, s32, s32);
extern void func_00429D18(Moby *, Player *, Vars *, s32, s32);
extern void func_0042BAB8(Moby *, s32, vu0_q, s32, s32, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern void shadow_blob_add(Moby *, f32, f32);
extern Motion *func_004765F0(Moby *);
extern Health *func_00476690(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern void func_004EA490(Guber *, vu0_q *, vu0_q *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern Guber *func_005112C8(Moby *);
extern s32 weapon_get_level(s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern Entry *func_L00_00701468(s32);
extern Moby *func_L01_003E7248(vu0_q *, vu0_q *, s32, Player *, vu0_q *, s32, s32, s32, s32);
extern Moby *func_L01_003E9D00(vu0_q *, vu0_q *, s32, Player *, vu0_q *, s32, s32, s32, s32);
extern void func_L01_0040F2B8(Moby *);
extern s32 func_L01_0040F2F0(Sweep *, Moby *);
extern void func_L01_0040F338(Moby *);
extern s32 func_L01_006369E8(Sweep *, s32);

/* The object that stands for a player, -1 without one. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->owner : -1;
    } else {
        index = -1;
    }
    return index;
}

/* Tests a line for a player's shot. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 flags, Moby *skip, s32 index) {
    func_004EE000(owner_of(index));
    return coll_test_line(from, to, flags, skip, 0);
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005112C8(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Whether an object is gone or about to go. */
#define IS_GONE(moby) ((moby) == NULL || (moby)->f20 == 0xFE || (moby)->f20 == 0xFD)

/* Whether an object is one of the two kinds of shield. */
static __inline__ s32 is_shield(Moby *moby) {
    s32 shield = 0;

    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->fBC == 0x186D || moby->fBC == 0x10A9)) {
        shield = 1;
    }
    return (u8)shield;
}

/* Whether an object is in a state. */
static __inline__ s32 in_state(Moby *moby, s32 state) {
    return moby->f20 == state;
}

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || 1021.0f < vec_x(p) || vec_y(p) < 2.0f || 1021.0f < vec_y(p) ||
        vec_z(p) < 2.0f || 1021.0f < vec_z(p)) {
        outside = 1;
    }
    return (u8)outside;
}

/* The upgrade that throws small charges about. */
static __inline__ void scatter(Moby *moby, Vars *vars) {
    Entry entry = *func_L00_00701468(4);
    s32 level = weapon_get_level(vars->f90->inventory, 7);
    f32 speed;

    if (level < 10) {
        speed = entry.f2C * (level + 1);
    } else {
        speed = entry.f2C * 10.0f + (level - 9) * entry.f2C * 0.111111f;
    }
    func_0042BAB8(moby, entry.f28, 0, 0x800, entry.f26 - (entry.f26 >> 2), entry.f26 + (entry.f26 >> 2), 7,
                  0.16666667f, speed * vars->f90->f2FB0);
}

/* The flight: the shot is swept from its last place, and bursts or sticks where it meets something. */
static __inline__ void fly(Moby *moby, Vars *vars) {
    f32 radius = 0.25f;
    f32 x, y;
    vu0_q way;
    vu0_q from;
    vu0_q down;
    s32 hidden;
    s32 hit;

    func_L01_0040F338(moby);
    {
        Options options = {{0, 0x108A, 0x207B, 0x268B, 0x23F7}};
        Sweep sweep;
        Sweep *path;
        Hook *hook;

        sweep.start = vars->f60;
        sweep.end = moby->f10;
        sweep.velocity = vars->f40;
        sweep.moby = moby;
        sweep.options = &options;
        sweep.mode = 5;
        sweep.radius = radius;
        sweep.f40 = 0.5f;
        sweep.f44 = 1.0f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f58 = 0;
        hidden = 0;
        if (vars->f94->f98) {
            vars->f94->f98 = 0;
            hidden = 1;
        }
        hook = class_vtable_get(0x260A, 0, 4);
        if (hook != NULL) {
            hook->f0(0);
        }
        path = &sweep;
        hit = func_L01_006369E8(path, vars->f90->index);
        vars->f99 = hit;
        if (hook != NULL) {
            hook->f0(1);
        }
        if (hidden) {
            vars->f94->f98 = vars->f94->f24->f10;
        }
        if (sweep.moby != NULL && sweep.moby == vars->f94) {
            if (func_0054A7E0(vars->f90->inventory, 7) == 2) {
                radius = 2.0f;
            }
            sweep.start = vars->f60;
            sweep.end = moby->f10;
            sweep.velocity = vars->f40;
            sweep.options = &options;
            sweep.mode = 2;
            sweep.radius = radius;
            sweep.f40 = 0.5f;
            sweep.f44 = 1.0f;
            sweep.moby = NULL;
            sweep.f48 = 0;
            sweep.f4C = 0;
            sweep.f58 = 0;
        } else if (hit) {
            moby->f20 = 4;
        }
        if (func_0054A7E0(vars->f90->inventory, 7) == 2) {
            func_00421800(moby, 0.0f, 1.0f);
            vars->f70 = sweep.start;
        } else {
            moby->f10 = sweep.end;
            vars->f40 = sweep.velocity;
            vars->f70 = sweep.start;
        }
        path = &sweep;
        if (func_L01_0040F2F0(path, vars->f94)) {
            Guber *player = player_of(sweep.moby);
            Health *health;
            Hook *hook;

            if (player != NULL) {
                func_004EA490(player, &sweep.moby->f10, &way);
            } else {
                way = vu0_scale_xyz(unit_of(vars->f80), vu0_const_x(0xBF800000));
            }
            from = moby->f10;
            health = func_00476690(sweep.moby);
            if (health != NULL) {
                from = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_load_x(health->f14)));
            }
            way = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_const_x(0xC0400000)));
            if (sweep.moby != NULL && func_0054A7E0(vars->f90->inventory, 7) == 2) {
                Motion *motion = func_004765F0(sweep.moby);

                if (motion == NULL && sweep.moby->fB8 != NULL) {
                    motion = func_004765F0(sweep.moby->fB8);
                    if (motion == NULL || motion->f5C != sweep.moby) {
                        motion = NULL;
                    }
                }
                if (motion != NULL && (motion->f0 & 0x8000)) {
                    motion = NULL;
                }
                if (motion != NULL || sweep.moby->f24->f46 == 13) {
                    if (motion == NULL) {
                        vars->f30 = sweep.moby;
                        vars->f34 = NULL;
                    } else if (motion->f5C == sweep.moby) {
                        vars->f30 = sweep.moby->fB8;
                        vars->f34 = sweep.moby;
                    } else {
                        vars->f30 = sweep.moby;
                        vars->f34 = motion->f5C;
                    }
                    vars->f20 = vars->f40;
                    vars->f70 = vu0_scale_xyz(unit_of(way), vu0_const_x(0xBF800000));
                    moby_set_state(moby, 2, -1);
                    return;
                }
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
            hook = class_vtable_get(0x260A, 0, 4);
            if (hook != NULL) {
                hook->f0(0);
            }
            if (trace(&from, &way, 6, sweep.moby, vars->f90->index)) {
                if (is_shield(trace_result.f18) && in_state(trace_result.f18, 3)) {
                    moby_set_state(trace_result.f18, 4, -1);
                }
            }
            func_004EE150();
            if (hook != NULL) {
                hook->f0(1);
            }
            moby->f10 = D_00242360[0];
            vars->f70 = unit_of(D_00242360[2]);
        }
        func_004EA1C8(&moby->f10, &down, 0);
        down = vu0_resize_copy(down, -1.0f);
        down = vu0_add_xyz(moby->f10, down);
        timer_tick(&vars->f9C);
        if (vars->f9C < 160 && coll_test_line(&moby->f10, &down, 0, moby, 0)) {
            vars->f70 = unit_of(coll_normal);
            moby_set_state(moby, 4, -1);
        }
    }
    x = angle_add(moby->fF0, vars->f50);
    y = angle_add(moby->fF4, vars->f54);
    moby->fF0 = x;
    moby->fF4 = y;
}

/* The first moments on an object. */
static __inline__ void stick(Moby *moby, Vars *vars) {
    f32 x, y;

    if (IS_GONE(vars->f30) || func_004765F0(vars->f30) == NULL || (func_004765F0(vars->f30)->f4 & 0x100)) {
        moby_set_state(moby, 4, -1);
    } else {
        Entry entry = *func_L00_00701468(2);

        func_00421CC8(moby, vars, entry.f26, 1, 3, 4, 1);
    }
    vars->fAC++;
    x = angle_add(moby->fF0, vars->f50 * 0.5f);
    y = angle_add(moby->fF4, vars->f54 * 0.5f);
    moby->fF0 = x;
    moby->fF4 = y;
}

/* The wait on an object, with a small hurt twice a second. */
static __inline__ void hold(Moby *moby, Vars *vars) {
    if (IS_GONE(vars->f30) || func_004765F0(vars->f30) == NULL || (func_004765F0(vars->f30)->f4 & 0x100)
        || (vars->f30->f34 & 1)) {
        moby_set_state(moby, 4, -1);
    } else {
        Entry entry = *func_L00_00701468(2);

        func_00422130(moby, vars, entry.f26, 4, 1);
        if (++vars->fAC % 30 == 0) {
            moby_damage_queue_hit(vars->f30, moby, entry.f28 * 30.0f / entry.f26, 0x20800, moby->f10, 0);
        }
    }
}

/* The burst. */
static __inline__ void burst(Moby *moby, Vars *vars) {
    s32 near = 1;
    s32 visible;

    sound_play_moby(0, 0, moby);
    if (func_0054A7E0(vars->f90->inventory, 7) == 4) {
        scatter(moby, vars);
    }
    visible = 1;
    if (func_0054A7E0(vars->f90->inventory, 7) == 2) {
        near = vars->fAC < 7;
        func_00422130(moby, vars, -1, 4, 0);
        func_00429D18(moby, vars->f90, vars, 7, !near);
    }
    if (func_0054A7E0(vars->f90->inventory, 7) == 1) {
        s32 level = weapon_get_level(vars->f90->inventory, 7);
        f32 size;

        if (level < 10) {
            size = (level + 1) * 3.0f;
        } else {
            size = (level - 9) * 0.333333f + 30.0f;
        }
        if (D_0021E824 == 1) {
            size = 10.0f;
        }
        func_0041FB10(moby->f10, vars->f40, vars->f70, vars->f90, vars->fA8, size, 7);
        near = 0;
    }
    if (vars->fB0 == 0) {
        vu0_q up = unit_of(vars->f70);
        s32 aimed = 1;

        if (vars->f99 == 0) {
            up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
            aimed = 0;
        }
        func_L01_003E7248(&moby->f10, &up, vars->fA4, vars->f90, &vars->f80, near, aimed, visible, 0);
    } else {
        vu0_q up = unit_of(vars->f70);
        s32 aimed = 1;

        if (vars->f99 == 0) {
            up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
            aimed = 0;
        }
        func_L01_003E9D00(&moby->f10, &up, vars->fA4, vars->f90, &vars->f80, near, aimed, visible, vars->fB0);
        func_L01_003E7248(&moby->f10, &up, vars->fA4, vars->f90, &vars->f80, 1, 1, 1, vars->fB0);
    }
}

/* Runs a shot that flies straight, bounces or sticks to what it hits as its upgrade says, and bursts at the end: in its
 * flight it is swept against the level and what it meets, on an object it waits for its fuse. */
void func_L01_0040F3E0(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        moby_set_state(moby, 1, -1);
    case 1:
        fly(moby, vars);
        break;
    case 2:
        stick(moby, vars);
        break;
    case 3:
        hold(moby, vars);
        break;
    case 4:
        burst(moby, vars);
        func_L01_0040F2B8(moby);
        return;
    }

    shadow_blob_add(moby, 0.75f, 0.0f);
    if (moby->f6A <= 0xFFFE) {
        moby->f6A++;
    }
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD && is_outside(moby->f10)) {
        func_L01_0040F2B8(moby);
    }
}
