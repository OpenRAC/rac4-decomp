/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s32 held;
} Buttons;

typedef struct {
    u8 pad0[0x2D8];
    s32 f2D8;
    u8 pad2DC[0x338 - 0x2DC];
    f32 f338;
} Rider;

typedef struct {
    vu0_q (*way)(Moby *);
    s32 (*buttons)(Moby *);
} Control;

typedef struct {
    s32 f0;
    Rider *(*hero)(Moby *);
    Rider *(*rider)(Moby *);
    Moby *(*driver)(Moby *);
    Control *(*control)(Moby *);
    void (*mark)(Moby *, s32);
} Methods;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    s32 f20;
    u8 pad24[0x3B - 0x24];
    u8 f3B;
    u8 pad3C[0x42 - 0x3C];
    u8 f42;
    u8 f43;
    u8 pad44[0x4C - 0x44];
    Methods *methods;
    s32 wheel[2];
    u8 pad58[0x68 - 0x58];
    f32 f68[2];
    u8 pad70[0xD0 - 0x70];
    Moby *parts[4];
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *owner;
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    u8 padF0[0x100 - 0xF0];
};

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 kind;
    f32 damage;
    s32 f20;
} Damage;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad8[0x18 - 8];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s16 f24;
    u8 pad26[0x2A - 0x26];
    s16 f2A;
} Health;

typedef struct {
    u32 id;
} Guber;

extern s32 game_frame_count;
extern s32 current_level;
extern u8 D_0021DE36;
extern s32 D_0021E824;
extern u32 D_00220620;
extern u32 D_00220628;
extern Moby *moby_array;
extern Moby *sphere_hit_mobys[];
extern f32 D_003BAAE0[];

extern s32 func_00453568(void *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_set_state(Moby *, s32, s32);
extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern Health *func_00476690(Moby *);
extern vu0_q func_004FE028(vu0_q, f32);
extern Guber *func_005112C8(Moby *);
extern Rider *func_0053CC88(Moby *);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, void *, f32);
extern s32 func_L01_004EDFE8(Moby *, Vars *);
extern void walker_read_drive_input(Moby *, Vars *, Rider *, vu0_q *, s32 *);
extern void func_L01_004EE520(Moby *, Vars *);
extern s32 func_L01_004EFC68(Moby *);
extern s32 func_L01_004EFF68(f32, Moby *, Vars *, f32, f32);
extern void func_L01_004EFFE0(Moby *, Vars *);
extern void walker_drive_step(Moby *, Vars *, vu0_q *, s32);
extern void walker_physics_step(Moby *, Vars *, s32);
extern void func_L01_004F5970(Moby *, Vars *);
extern void func_L01_004F59B0(Moby *, Vars *);
extern void func_L01_004F5A30(Moby *, Vars *);
extern void moby_pool_release(Moby *);
extern s32 func_L01_005917A0(Moby *);
extern void func_L01_006B31B0(Moby *);
extern void func_L01_006B3270(Moby *);

/* The square of the distance between two points. */
static __inline__ f32 square_distance(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q gap = vu0_sub_xyz(a, b);

    gap = vu0_sum_lo_xyz(vu0_square(gap), vu0_ones());
    saved[0] = gap;
    return vu0_read_x(gap);
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005112C8(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* Updates a vehicle: its engine, the way its driver steers, and what its wheels run over. */
void func_L01_004ED858(Moby *moby) {
    Vars *vars;
    Moby *owner;
    Methods *methods;
    Rider *hero, *rider;
    vu0_q before;
    s32 ok, i;

    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby_pool_release(moby);
        return;
    }
    vars = moby->vars;
    owner = moby->owner;
    methods = vars->methods;
    hero = methods->hero(owner);
    func_L01_004F5970(moby, vars);
    func_L01_004F59B0(moby, vars);
    rider = methods->rider(owner);
    if (rider != 0 && (rider->f2D8 & 8)) {
        return;
    }
    before = moby->pos;
    vars->f3B = 0;
    func_00453568(&vars->f43);
    if (owner->state == 2) {
        return;
    }
    if (owner->state == 5) {
        if (moby->state != 3) {
            ok = func_L01_004EFF68(0.3f, moby, vars, 0.015f, 0.0003f);
        } else {
            ok = func_L01_004EFF68(1.5f, moby, vars, 0.04f, 0.00075f);
        }
    } else if (moby->state != 3 && vars->f42 != 0) {
        if (D_0021E824 == 1 && vars->f43 != 0) {
            if (vars->f43 >= 11) {
                ok = func_L01_004EFF68(0.75f, moby, vars, 0.1f, 0.05f);
            } else {
                ok = func_L01_004EFF68(1.5f, moby, vars, 0.05f, 0.025f);
            }
        } else if (vars->f42 < 10) {
            ok = func_L01_004EFF68(0.5f, moby, vars, 0.1f, 0.05f);
        } else {
            ok = 1;
            vars->f20 = 0;
            vars->f18 = 1.5f;
        }
    } else {
        ok = func_L01_004EFF68(1.5f, moby, vars, 0.04f, 0.00075f);
    }
    methods->mark(moby->owner, 0);
    if (func_L01_004EDFE8(moby, vars)) {
        vu0_q way;
        Buttons buttons;
        Moby *driver;

        func_L01_004EE520(moby, vars);
        qzero_r(&way);
        buttons.held = 0;
        driver = methods->driver(moby->owner);
        if (driver != 0) {
            Control *control = methods->control(moby->owner);

            if (control->way != 0) {
                way = control->way(driver);
                way = func_004FE028(way, 1.0f);
            }
            if (control->buttons != 0) {
                buttons.held = control->buttons(driver);
            }
        } else if (hero != 0) {
            walker_read_drive_input(moby, vars, hero, &way, &buttons.held);
        }
        func_L01_004EFFE0(moby, vars);
        walker_drive_step(moby, vars, &way, buttons.held);
    } else if (func_L01_004EFC68(moby)) {
        vu0_q way;
        qzero_r(&way);

        if (vars->f43 == 0) {
            vars->f42 = 0;
        }
        walker_drive_step(moby, vars, &way, 0);
    } else if (ok) {
        if (vars->f43 == 0) {
            vars->f42 = 0;
        }
        func_L01_006B31B0(moby->owner);
        walker_physics_step(moby, vars, 1);
        func_L01_006B3270(moby->owner);
    }
    if (moby->state == 3 || square_distance(moby->pos, before) > 0.0001f) {
        vars->f3B = 1;
    }
    if ((game_frame_count + (moby - moby_array)) & 1) {
        f32 damage = 10.0f;
        s32 flags;

        if (moby->owner->kind == 0x2038) {
            damage *= func_0053CC88(moby->owner)->f338;
        } else {
            damage *= D_003BAAE0[(current_level - 1) % 20];
        }
        flags = 0x800;
        if (D_0021E824 != 1 && D_0021DE36 != 0) {
            flags = 0xC00;
        }
        for (i = 0; i < 2; i++) {
            if (vars->wheel[i] != -1) {
                Moby *part = vars->parts[vars->wheel[i]];
                vu0_q place;
                s32 falling = 0;
                s32 count;

                moby_joint_world_position(part, 2, &place);
                if (methods->driver(moby->owner) != 0 && vars->f68[i] < -0.0083333338f) {
                    falling = 1;
                }
                count = coll_test_sphere(&place, 0x800, part, 0, 0.75f);
                if (count != 0) {
                    vu0_q way = vu0_add_xyz(vu0_resize_at(&part->basis[0], 0.25f), part->basis[0]);

                    way = vu0_set_w(way, vu0_w_bits(0x45AFDF66));
                    {
                        Damage hit;

                        func_004742B0(&hit, part, flags, way, damage);
                        hit.f18 = 0;
                        hit.f19 = 2;
                        hit.kind = part->kind;
                        if (count > 0) {
                            Moby **found = sphere_hit_mobys;

                            do {
                                Moby *target = *found;

                                if (target->kind == 0x2073 || func_L01_005917A0(target)) {
                                    Health *health = func_00476690(target);

                                    if (health != 0) {
                                        hit.damage = (f32)health->f4 + 1.0f;
                                        health->f2A = 0;
                                        health->f18 = 0;
                                        health->f24 = 0;
                                    } else {
                                        hit.damage = 9999.9f;
                                    }
                                    moby_damage_queue(target, &hit);
                                } else if (player_of(target) != 0) {
                                    if (falling) {
                                        hit.damage = 100.0f;
                                        hit.flags = 8;
                                        moby_damage_queue(target, &hit);
                                        hit.damage = damage;
                                        hit.flags = flags;
                                    }
                                } else {
                                    hit.damage = damage;
                                    moby_damage_queue(target, &hit);
                                }
                                found++;
                            } while (--count != 0);
                        }
                    }
                }
            }
        }
    }
    methods->mark(moby->owner, 1);
    func_L01_004F5A30(moby, vars);
}
