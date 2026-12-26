/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    Moby *owner;
    f32 step_length;
} HookHeadVars;

typedef struct {
    u8 pad0[0x14];
    Moby *head;
    f32 f18;
    f32 f1C;
    f32 f20;
    Hero *hero;
    s32 f28;
    u8 pad2C[8];
    u8 owner_found;
    u8 pad35[0xB];
    vu0_q f40;
    vu0_q f50;
} HookGadgetVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    union {
        u16 h;
        u8 b;
    } f34;
    u8 pad36[0x1F];
    u8 anim_flags;
    u8 pad56[0x56];
    void *pvars;
    u8 padB0[0x10];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q up_direction;
};

typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x1A0];
    s32 buttons;
} PadButtons;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x88];
    vu0_q position;
    u8 padB0[0xE0];
    vu0_q f190;
    u8 pad1A0[0x12C];
    f32 height_above_ground;
    u8 pad2D0[0x2E];
    s16 airborne_frames;
    u8 pad300[0x70];
    s32 state_frames;
    u8 pad374[0x140];
    f32 rail_speed;
    u8 pad4B8[0x3C];
    s32 f4F4;
    u8 pad4F8[0x148];
    f32 anim_speed;
    u8 pad644[0x1860];
    Moby *grapple_target;
    u8 pad1EA8[0x10];
    s32 f1EB8;
    u8 pad1EBC[0xC];
    s32 hook_released;
    u8 pad1ECC[4];
    Moby *found_swing_target;
    Moby *swing_target;
    u8 pad1ED8[4];
    s16 is_swinging;
    u8 pad1EDE[0x422];
    s32 attack_button;
    u8 pad2304[0xC];
    s32 f2310;
    u8 pad2314[0x2B8];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[4];
    s32 previous_state_type;
    u8 pad25E0[0x8D];
    u8 is_local;
    u8 pad266E[0x7C6];
    s16 f2E34;
    u8 pad2E36[0x98];
    u8 crouch_throwing;
    u8 pad2ECF;
    u8 crouch_kept;
    u8 pad2ED1[0x2F];
    PadButtons *f2F00;
};

s32 D_L01_00220F00 = 0;
extern s32 D_00221318;
extern s32 draw_callbacks;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 hero_get_weapon_anim(Hero *, s32);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern void hero_set_anim(Hero *, s32, s32, s32, f32);
extern s32 func_00526388(Hero *);
extern void hook_glow_draw(void *);
extern void electric_arcs_update(Moby *);
extern void swingshot_cable_draw(void *);
extern Moby *hook_head_spawn(Moby *, f32);
extern void target_marker_add(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length_xyz(vu0_sub_xyz(a, b));
}

/* Whether the hero aims with the gadget. */
static __inline__ s32 is_aiming(Hero *hero) {
    s32 aiming = 0;

    if (hero->state == 1 || hero->state == 29 || hero->crouch_throwing || hero->crouch_kept) {
        aiming = 1;
    }
    return aiming;
}

/* Puts a mark on a target, or on the gadget itself. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 size, vu0_q *at) {
    if (hero->is_local) {
        target_marker_add(hero->methods->f4C(hero), moby, color, size, at, 0x24, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

static __inline__ s32 blocked(vu0_q *from, Moby *to) {
    return coll_test_line(from, &to->position, 2, 0, 0);
}

static __inline__ void copy_basis(Moby *to, Moby *from) {
    to->fC0 = from->fC0;
    to->fD0 = from->fD0;
    to->up_direction = from->up_direction;
}

/* The way from one point to another. */
static __inline__ vu0_q between(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

static __inline__ void subtract(vu0_q *out, vu0_q to, vu0_q from) {
    *out = vu0_sub_xyz(to, from);
}

static __inline__ s32 exceeds(f32 value, f32 limit) {
    return value > limit;
}

/* Whether two points are further apart than a distance. */
static __inline__ s32 further(vu0_q a, vu0_q b, f32 limit) {
    return limit < distance(b, a);
}

static __inline__ void change_state(Hero *hero, s32 state, s32 now) {
    hero->methods->set_state(hero, state, now, 0, 1);
}

static __inline__ void stand(Hero *hero) {
    change_state(hero, 0, 0);
    hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 0, 12.0f);
}

/* Updates the hero's hook gadget: it marks targets, throws the hook at a swing or pull target, reels it back and, for a
 * marked target, waits out the blow. The moby's state byte selects the phase. */
void hero_hook_gadget_update(Moby *moby) {
    HookGadgetVars *vars = moby->pvars;
    Hero *hero;
    HookHeadVars *head;

    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->hero);
        if (!vars->owner_found) {
            sound_play_moby_pal(5, 0, moby);
            vars->owner_found = 1;
        }
    }
    hero = vars->hero;
    if (hero->state == 1) {
        change_state(hero, 29, 1);
    }
    if (vars == 0) {
        return;
    }
    head = 0;
    if (vars->head == 0) {
        vars->head = hook_head_spawn(moby, 0.96000004f);
    }
    if (vars->head) {
        head = vars->head->pvars;
    }
    if (((u8)is_aiming(hero) || func_00526388(hero) == 2) && hero->state_frames >= 2) {
        mark(hero, moby, 0xFF0000FF, 1.0f, 0);
        if (hero->found_swing_target && hero->found_swing_target->f31) {
            mark(hero, moby, 0xFFFF0000, 1.4f, &hero->found_swing_target->position);
        }
    }
    moby_joint_world_position_pal(moby, 0, &vars->f40);
    moby_joint_world_position_pal(moby, 1, &vars->f50);
    vars->f50 = vu0_sub_z(vars->f50, vu0_const_x(0x3CA3D70A));
    if ((u32)(moby->state - 2) >= 19 && vars->head) {
        moby_joint_world_position_pal(moby, 0, &vars->head->position);
        copy_basis(vars->head, moby);
        vars->head->f34.h |= 0x41;
    }
    switch (moby->state) {
    case 0:
    case 1:
        if (moby->anim_flags & 2) {
            moby->state = 1;
        }
        hero_take_weapon_message(hero, 0, 1, 0);
        if (hero->state == 35 || (hero->state_type == 15 && hero->f4F4)) {
            if (head) {
                vars->f20 = 0.28f;
                vars->f1C = 1.0f;
                vars->f28 = 0;
                vars->f18 = 0.0f;
                head->step_length = 0.96000004f;
                sound_play_moby_pal(0, 0, moby);
                moby->state = 2;
            }
        } else if (hero->state == 43 && head && hero->swing_target) {
            f32 way = distance(hero->swing_target->position, vars->head->position);
            s32 ticks;

            if (hero->f2310 <= 24) {
                ticks = 4;
            } else {
                ticks = 6;
            }
            head->step_length = way / (f32)ticks;
            vars->f20 = 0.28f;
            vars->f1C = 1.0f;
            vars->f18 = 0.0f;
            sound_play_moby_pal(0, 0, moby);
            moby->state = 9;
        }
        break;
    case 2: {
        Point probe;
        vu0_q way;
        f32 reach;

        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        way = between(vars->head->position, hero->grapple_target->position);
        reach = head->step_length;
        reach += length_xyz(hero->f190);
        if (hero->state_type == 15) {
            reach += hero->rail_speed;
        } else if ((hero->previous_state_type == 4 || hero->previous_state_type == 2) && hero->height_above_ground > 2.0f) {
            reach = 0.96000004f;
        }
        probe.q = hero->position;
        probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
        if (blocked(&probe.q, hero->grapple_target)) {
            if (hero->height_above_ground > 0.5f) {
                change_state(hero, 6, 1);
            } else {
                stand(hero);
            }
            moby->state = 6;
        } else if ((u8)further(hero->grapple_target->position, vars->head->position, reach)) {
            way = vu0_resize_at(&way, reach);
            vars->head->position = vu0_add_xyz(vars->head->position, way);
        } else {
            vars->head->position = hero->grapple_target->position;
            moby->state = 3;
        }
        break;
    }
    case 3:
        sound_play_moby_pal(1, 0, moby);
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        vars->head->position = hero->grapple_target->position;
        moby->state = 4;
        break;
    case 4: {
        Point probe;

        moby_joint_world_position_pal(moby, 0, &probe.q);
        probe.q = hero->position;
        probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
        if (blocked(&probe.q, hero->grapple_target)) {
            if (hero->airborne_frames) {
                change_state(hero, 6, 1);
            } else {
                change_state(hero, 0, 1);
            }
            moby->state = 6;
            break;
        }
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        vars->f20 *= 0.88f;
        vars->f18 += 0.6981317f;
        if (vars->f20 < 0.16800001f) {
            hero->f4F4 = 0;
            if (vars->head && distance(vars->head->position, hero->position) > 3.5f) {
                if (!(hero->f2F00->buttons & hero->attack_button)) {
                    hero->hook_released = 1;
                    stand(hero);
                    moby->state = 6;
                } else {
                    sound_play_moby_pal(2, 0, moby);
                    if (hero->f1EB8) {
                        change_state(hero, 37, 1);
                    } else {
                        change_state(hero, 36, 1);
                    }
                    moby->state = 5;
                }
            } else {
                change_state(hero, 0, 1);
                moby->state = 6;
            }
        }
        break;
    }
    case 5:
        vars->head->position = hero->grapple_target->position;
        vars->f20 *= 0.88f;
        vars->f18 += 0.6981317f;
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        if ((u32)(hero->state - 36) >= 2) {
            moby->state = 6;
        }
        break;
    case 6:
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        head->step_length = 1.6000001f;
        moby->state = 7;
        break;
    case 7: {
        Point probe;
        vu0_q way;
        f32 reach;

        moby_joint_world_position_pal(moby, 0, &probe.q);
        way = vu0_sub_xyz(probe.q, vars->head->position);
        reach = head->step_length;
        reach += length_xyz(hero->f190);
        if ((u8)further(probe.q, vars->head->position, reach)) {
            vu0_q step = vu0_resize_copy(way, reach);

            vars->head->position = vu0_add_xyz(vars->head->position, step);
            callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        } else {
            vars->head->position = probe.q;
            moby->state = 1;
        }
        break;
    }
    case 9: {
        vu0_q way;

        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        way = between(vars->head->position, hero->swing_target->position);
        if (length_xyz(way) > head->step_length) {
            way = vu0_resize_at(&way, head->step_length);
            vars->head->position = vu0_add_xyz(vars->head->position, way);
        } else {
            vars->head->position = hero->swing_target->position;
            moby->state = 11;
            sound_play_moby_pal(1, 0, moby);
        }
        break;
    }
    case 10:
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        moby->state = 11;
        break;
    case 11:
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        vars->f20 *= 0.27999997f;
        vars->f18 += 0.6981317f;
        if (vars->f20 < 0.16800001f) {
            hero->is_swinging = 1;
            moby->state = 12;
        }
        break;
    case 12:
        if (hero->grapple_target) {
            Point probe;

            probe.q = hero->position;
            probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
            if (blocked(&probe.q, hero->swing_target)) {
                if (hero->height_above_ground > 0.5f) {
                    change_state(hero, 6, 1);
                } else {
                    stand(hero);
                }
                moby->state = 13;
                break;
            }
        }
        if (hero->swing_target) {
            vars->head->position = hero->swing_target->position;
        }
        vars->f20 *= 0.27999997f;
        vars->f18 += 0.6981317f;
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        if (hero->state != 43) {
            moby->state = 13;
        }
        break;
    case 13:
        callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        head->step_length = 1.6000001f;
        moby->state = 14;
        break;
    case 14: {
        Point probe;
        vu0_q way;

        moby_joint_world_position_pal(moby, 0, &probe.q);
        subtract(&way, probe.q, vars->head->position);
        if ((u8)exceeds(distance(vars->head->position, probe.q), head->step_length)) {
            way = vu0_resize_at(&way, head->step_length);
            vars->head->position = vu0_add_xyz(vars->head->position, way);
            callback_list_append_pal(&D_00221318, swingshot_cable_draw, moby);
        } else {
            vars->head->position = probe.q;
            moby->state = 1;
        }
        if (hero->state == 43 && head) {
            head->step_length = length_xyz(between(vars->head->position, hero->swing_target->position)) / 10.0f;
            vars->f1C = 1.0f;
            vars->f20 = 0.0f;
            vars->f18 = 0.0f;
            moby->state = 9;
        }
        break;
    }
    case 22:
        if (timer_tick_pal(&D_L01_00220F00)) {
            hero->anim_speed = 1.0f;
            D_L01_00220F00 = 6;
            moby->state = 23;
        }
        break;
    case 8:
    case 25:
        break;
    }
    electric_arcs_update(moby);
    if ((moby->f34.b ^ 1) & 1) {
        if (hero && hero->f2E34 == 0) {
            callback_list_append_pal(&draw_callbacks, hook_glow_draw, moby);
        }
    }
}
