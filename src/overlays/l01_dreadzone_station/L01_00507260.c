/* cflags: -G16 @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 size;
} Class;

typedef struct {
    u8 pad0[0x50];
    s32 drive;
    u8 pad54[0x85 - 0x54];
    u8 f85;
    u8 pad86[0x260 - 0x86];
    s16 hits[15];
    u8 pad27E[2];
    f32 health;
    s32 full;
    u8 f288;
    u8 pad289[0x310 - 0x289];
    vu0_q aim;          /* where its target is */
    Moby *target;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x408 - 0x330];
    s32 color;
    s32 f40C;
    u8 pad410[0x614 - 0x410];
    s32 glow_time;
    Moby *glow;
    s32 fired;
    u8 pad620[0x6A8 - 0x620];
    s32 f6A8;
    u8 pad6AC[0x6C8 - 0x6AC];
    s32 f6C8;
    f32 f6CC;
    vu0_q path[3];
    vu0_q lob;          /* where a thrown thing goes to */
    vu0_q seen;         /* where the target was last */
    vu0_q spot;         /* a place to walk to */
    u8 pad730[4];
    s32 f734;
    s32 f738;
    s32 walk_time;
    u8 pad740[8];
    s32 sound;
    s32 mood;
    s32 f750;
    u8 pad754[0xC];
    vu0_q drift;        /* the mean step of the target */
    vu0_q lead;         /* the place it shoots at */
    f32 side;           /* 1 or -1: the way it turns */
    f32 f784;
    u8 pad788[8];
    f32 turn_speed;
    s32 throws;
    s32 pose;
    u8 pad79C[4];
    s32 tint;
    f32 stretch;
    f32 thin;
    f32 fade;
    vu0_q frame[4];     /* rows before it left */
    vu0_q place;
    s32 ticks;
    s32 f804;
    f32 last_health;
    s32 glow_ticks;
    s32 said;           /* when it last spoke */
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 f23;
    Class *class_;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x1E];
    u8 anim;
    u8 f55;
    u8 pad56[0x11];
    u8 f67;
    u8 pad68;
    u8 stage;
    u16 age;
    u8 pad6C[4];
    f32 size;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[4];
};

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

extern void func_L01_00509410(Moby *);
extern s32 func_L01_00509890(Moby *);
extern void func_L01_0050B4B8(Moby *, s32);
extern void func_L01_0050AF48(Moby *, s32, s32, s32);
extern void func_L00_006295A0(s32, s32, s32);
extern s32 func_L00_005C98F0(s16, s16, u32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 rand_below(s32);
extern void func_0047BC80(Moby *);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern s32 timer_tick(s32 *);
extern void func_L01_0050B5B8(Moby *);
extern s32 func_L01_005AB2A0(Moby *, vu0_q, f32, vu0_q);
extern s32 func_L01_005AB390(Moby *, vu0_q);
extern void func_L01_005AB318(Moby *, f32);
extern void func_L01_005A2D10(Moby *);
extern f32 lerp_float(f32, f32, f32);
extern s32 func_00488980(Moby *, f32, f32, f32);
extern void func_L01_0050BE88(Moby *);
extern f32 angle_add(f32, f32);
extern void func_L01_0050A3A0(Moby *);
extern void func_L01_0050B608(Moby *, s32, s32);
extern s32 anim_passed_frame_mp(Moby *, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void func_L01_0050B2A0(Moby *, f32);
extern f32 func_00474E20(vu0_q, vu0_q, f32 *, f32, f32);
extern void *func_L01_0050C020(Moby *, vu0_q *, vu0_q *, s32, s32, f32, f32);
extern s32 func_L01_0050B658(Moby *, s32, s32);
extern s32 func_L01_0050B960(Moby *);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern s32 color_mix(s32, s32, f32);
extern void func_004700B0(Moby *, s32, s32, s32);
extern void func_L01_0050A5B8(Moby *, s32);
extern void func_L01_0050BD98(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L01_0050AB10(vu0_q *, s32 *, f32);
extern void func_L01_0050A810(Moby *);
extern void func_L01_0050AE48(Moby *);
extern void func_L01_0050BF28(Moby *);
extern f32 func_0046C060(Moby *);
extern void func_L01_0050B3A0(Moby *);
extern s32 func_L01_0050ADF0(Moby *);
extern void func_L01_0050A110(Moby *, s32);
extern s32 func_L01_00509D48(Moby *);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void func_L01_0050AA28(Moby *);
extern void func_L01_0050BC88(Moby *);
extern Moby *moby_spawn(s32, s32);
extern void func_0047B9B8(Moby *, Moby *);
extern void func_004DFF28(s32 *, Moby *, s32);
extern void moby_delete(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void func_L01_00509E20(Moby *, s32);
extern void func_L01_00509E68(Moby *);
extern s32 game_state;
extern s32 game_frame_count;
extern s32 draw_callbacks;
extern s32 D_00222B50[2];
extern vu0_q station_boss_arena_center;
extern void func_L01_0050A310(void);
extern void func_L01_00507170(void);
extern void func_L01_00507168(void);
s32 D_00222730[4] = {0, 0, 0, 0};
void (*D_00222740)(void) = func_L01_0050A310;
void (*D_00222748[2])(void) = {func_L01_00507170, func_L01_00507168};

/* The smaller of x and most. */
static __inline__ f32 at_most(f32 x, f32 most) {
    return x > most ? most : x;
}

/* The larger of x and least. */
static __inline__ f32 at_least(f32 x, f32 least) {
    return x < least ? least : x;
}

/* The part x is of whole. */
static __inline__ f32 part_of(f32 x, f32 whole) {
    return x / whole;
}

/* Degrees in radians. */
static __inline__ f32 radians(f32 degrees) {
    return degrees * 0.017453292f;
}

/* A speed a second as one a frame. */
static __inline__ f32 per_frame(f32 speed) {
    return speed * 0.016666668f;
}

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The part of v that points along axis. */
static __inline__ vu0_q along(vu0_q v, vu0_q axis) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q part, whole;
    s32 acc;

    part = vu0_sum_acc(vu0_mul(v, axis), ones, acc);
    saved[0] = part;
    whole = vu0_sum_acc(vu0_mul(axis, axis), ones, acc);
    saved[0] = whole;
    return vu0_scale_here(axis, vu0_float_x(vu0_read_x(part) / vu0_read_x(whole)));
}

/* The size a moby has when nothing stretches it. */
static __inline__ f32 full_size(Moby *moby) {
    return moby->class_->size * 1.875f;
}

/* How fast a thing has to be thrown to come so far. */
static __inline__ f32 throw_speed(f32 far, f32 frames) {
    return (far / frames + 0.2f) * 0.25f;
}

/* The way from one place to another. */
static __inline__ vu0_q way_from(const vu0_q *to, const vu0_q *place) {
    vu0_q from = *place;

    return vu0_sub_xyz(*to, from);
}

/* Gives the first row a length. */
static __inline__ void resize_first(vu0_q *rows, f32 length) {
    rows[0] = vu0_resize_copy(rows[0], length);
}

/* Gives the second row a length. */
static __inline__ void resize_second(vu0_q *rows, f32 length) {
    rows[1] = vu0_resize_copy(rows[1], length);
}

/* Makes the model as thin as it is stretched. */
static __inline__ void stretch_model(Moby *moby, Vars *vars) {
    vars->thin = 1.0f / vars->stretch;
    moby->size = full_size(moby) * vars->stretch;
    resize_first(moby->basis, vars->thin / (vars->stretch * vars->stretch * vars->stretch * vars->stretch));
    resize_second(moby->basis, vars->thin / (vars->stretch * vars->stretch * vars->stretch));
}

/* x before a step of 0.17 of the way to 1. */
static __inline__ f32 undone(f32 x) {
    f32 rate = 0.83f;

    return (x - 0.17000002f) / rate;
}

/* Tints a moby. */
static __inline__ void set_tint(Moby *moby, s32 tint) {
    s32 blue = (tint >> 16) & 0xFF;
    s32 green = (tint >> 8) & 0xFF;

    func_004700B0(moby, tint & 0xFF, green, blue);
}

/* Copies three rows and ends them with a fourth. */
static __inline__ void copy_frame(vu0_q *out, const vu0_q *rows) {
    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_axis3(out);
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->entered ^ 1) & 1;

    if (fresh != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Starts an animation unless it runs already. */
static __inline__ void play(Moby *moby, s32 anim, s32 blend, f32 start) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, blend, start);
    }
}

/* Lets go of what it holds. */
static __inline__ void let_go(Moby *moby, Vars *vars) {
    if (vars->f32E <= 0) {
        func_0047BC80(moby);
    }
}

/* Says one of its lines and notes the time. */
static __inline__ void say(Vars *vars, s32 voice, s32 line) {
    if (func_L00_005C98F0(voice, line, 0x4650, 2)) {
        vars->said = game_frame_count;
    }
}

/* Says the one line, or half the time the other one if it has not spoken for a while. */
static __inline__ void say_either(Vars *vars, s32 voice, s32 line, s32 voice2, s32 line2) {
    if (game_frame_count - vars->said > 900 && rand_below(2) != 0) {
        say(vars, voice, line);
    } else {
        say(vars, voice2, line2);
    }
}

/* Whether it has walked long enough, or is far from its target or its home. */
static __inline__ s32 walked_off(Moby *moby, Vars *vars) {
    s32 r = 0;

    if (timer_tick(&vars->walk_time) ||
        (vars->target != 0 && flat_length(vu0_sub_xyz(moby->position, vars->target->position)) > 15.0f) ||
        flat_length(vu0_sub_xyz(moby->position, station_boss_arena_center)) > 24.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Sets out to the way across, square to way and front. */
static __inline__ void side_way(vu0_q *out, vu0_q way, vu0_q front) {
    *out = vu0_cross_xyz(front, way, front);
}

/* The way across, square to way and front. */
static __inline__ vu0_q right_of(vu0_q way, vu0_q front) {
    vu0_q r;

    side_way(&r, way, front);
    return r;
}

/* Whether the target is on the side it turns to. */
static __inline__ s32 on_side(Vars *vars, vu0_q way, vu0_q front) {
    s32 r = 0;
    vu0_q cross = right_of(way, front);

    if ((vars->side == 1.0f && vec_z(cross) > -0.0f) || (vars->side == -1.0f && vec_z(cross) < 0.0f)) {
        r = 1;
    }
    return (u8)r;
}

/* v with its height taken away. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/* Makes v a way on the ground, of length one. */
static __inline__ void flatten(vu0_q *v) {
    *v = flat(*v);
    vu0_normalize(v);
}

/* Ends the sound of the glow. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = sound_from_handle(vars->sound);

    if (sound != 0 && moby == sound->moby && sound->active != 0) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
}

/* Updates the last boss of the arena. The three turning speeds of state 5 are read before they are set while it has no
 * target, as on the disc. */
void func_L01_00507260(Moby *moby) {
    Vars *vars = moby->vars;
    f32 left, grown;

    if (game_state == 1 || game_state == 2) {
        return;
    }
    if (moby->state == 0) {
        func_L01_00509410(moby);
    }
    if (func_L01_00509890(moby)) {
        return;
    }
    if (moby->stage == 0) {
        if (vars->target != 0) {
            moby_set_state(moby, 3, 1);
            func_L00_006295A0(0, 0x400, 1);
        } else if (moby->age > 120) {
            moby->stage = 1;
            func_L01_0050B4B8(moby, 0);
            vars->mood = 4;
            func_L01_0050AF48(moby, 0x11, -1, 0);
            func_L00_006295A0(0, 0x400, 1);
        }
    }
    if (game_frame_count - vars->said > 1800) {
        switch (rand_below(9)) {
        case 0:
            say(vars, 0x2AD0, 0x424);
            break;
        case 1:
            say(vars, 0x2AD1, 0x425);
            break;
        case 2:
            say(vars, 0x2AD2, 0x426);
            break;
        case 3:
            say(vars, 0x2AD3, 0x427);
            break;
        case 4:
            say(vars, 0x2AD4, 0x428);
            break;
        case 5:
            say(vars, 0x2AD5, 0x429);
            break;
        case 6:
            say(vars, 0x2AD6, 0x42A);
            break;
        case 7:
            say(vars, 0x2AD8, 0x42C);
            break;
        case 8:
            say(vars, 0x2ADA, 0x42E);
            break;
        }
    }
    left = vars->health / vars->full;
    if (game_frame_count % 120 == 0 && game_frame_count - vars->said > 900 && vars->last_health - left > 0.15f) {
        switch (rand_below(3)) {
        case 0:
            say(vars, 0x2ADB, 0x42F);
            break;
        case 1:
            say(vars, 0x2ADC, 0x430);
            break;
        case 2:
            say(vars, 0x2ADE, 0x432);
            break;
        }
    }
    if (game_frame_count % 120 == 0) {
        vars->last_health = left;
    }
    switch (moby->state) {
    case 1:
        vars->f85 = 2;
        break;
    case 28:
        vars->f85 = 2;
        if (vars->target != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (enter_state(moby)) {
            vars->pose = vars->mood;
            let_go(moby, vars);
            if (vars->walk_time <= 120) {
                vars->walk_time = 120;
            }
        }
        func_00480EC8(moby, vars->aim, 0.165f);
        if (timer_tick(&vars->walk_time) ||
            (vars->target != 0 && flat_length(vu0_sub_xyz(moby->position, vars->target->position)) < 15.0f)) {
            vars->walk_time = 0;
            func_L01_0050B5B8(moby);
        }
        break;
    case 16:
        if (enter_state(moby)) {
            vars->pose = vars->mood;
            let_go(moby, vars);
            if (vars->walk_time < 45) {
                vars->walk_time = 45;
            }
        }
        func_L01_005AB2A0(moby, vu0_sub_xyz(moby->position, vu0_scale_xyz(moby->basis[0], vu0_const_x(0x41A00000))), 0.33f, vars->aim);
        if (walked_off(moby, vars)) {
            vars->walk_time = 0;
            func_L01_0050B5B8(moby);
        }
        break;
    case 17:
        if (enter_state(moby)) {
            vars->pose = vars->mood;
            let_go(moby, vars);
            if (vars->walk_time < 80) {
                vars->walk_time = 80;
            }
        }
        func_00480EC8(moby, vars->spot, 0.165f);
        if (timer_tick(&vars->walk_time) || flat_length(vu0_sub_xyz(moby->position, vars->spot)) < 2.0f) {
            vars->walk_time = 0;
            func_L01_0050B5B8(moby);
        }
        break;
    case 4: {
        f32 far = (flat_length(vu0_sub_xyz(moby->position, vars->aim)) + 0.025f) * 2.0f;
        vu0_q axis, step, way, aim, lead;
        f32 size;

        vars->f85 = 2;
        vars->f750 = 0;
        if (enter_state(moby)) {
            func_L01_005A2D10(moby);
            vars->pose = 4;
            vars->f40C |= 2;
            if (vars->target != 0) {
                vars->drift = vu0_sub_xyz(vars->target->position, vars->seen);
                vars->side = (f32)rand_below(2) * 2.0f - 1.0f;
            }
        } else if (moby->age != 0 && vars->target != 0) {
            vu0_q step;
            f32 share;

            vars->drift = vu0_scale_xyz(vars->drift, vu0_float_x((f32)moby->age / (f32)(moby->age + 1)));
            step = vu0_sub_xyz(vars->target->position, vars->seen);
            share = (f32)(moby->age + 1);
            step = vu0_scale_xyz(step, vu0_float_x(1.0f / share));
            vars->drift = vu0_add_xyz(vars->drift, step);
        }
        axis = vu0_from_quad(moby->basis[1]);
        aim = vars->aim;
        way = vars->drift;
        step = along(way, axis);
        way = step;
        size = flat_length(way);
        if (size < 0.06666667f) {
            way = vu0_scale_xyz(axis, vu0_const_x(0x3D888889));
            way = vu0_scale_xyz(way, vu0_load_x(vars->side));
        } else if (size < 0.13333334f) {
            size = lerp_float(0.06666667f, 0.13333334f, size - 0.06666667f);
            way = vu0_resize_at(&step, size);
        }
        lead = vu0_add_xyz(aim, vu0_scale_xyz(way, vu0_float_x(far * 2.0f)));
        vars->lead = vu0_copy(lead);
        if (vars->target != 0) {
            func_L01_005AB390(moby, vu0_sub_xyz(vars->lead, vu0_scale_xyz(vars->target->basis[1], vu0_const_x(0x3EB33333))));
            vars->seen = vars->target->position;
        } else {
            func_L01_005AB390(moby, lead);
        }
        if (moby->age > 30) {
            moby_set_state(moby, 5, -1);
            play(moby, 3, 5, 0.0f);
            func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.017453294f);
            say_either(vars, 0x2ACE, 0x422, 0x2AD9, 0x42D);
        }
        break;
    }
    case 5: {
        f32 slow, fast, start;

        if (vars->target != 0) {
            f32 t = part_of(flat_length(vu0_sub_xyz(moby->position, vars->target->position)) - 3.0f, 20.0f);

            slow = per_frame(radians(lerp_float(20.0f, 12.5f, t)));
            fast = per_frame(radians(lerp_float(35.0f, 22.5f, t)));
            start = per_frame(radians(lerp_float(25.0f, 15.0f, t)));
        }
        if (enter_state(moby)) {
            f32 side;

            vars->pose = 4;
            func_L01_005A2D10(moby);
            side = 1.0f;
            if (vec_z(vu0_cross_xyz(moby->basis[0], way_from(&moby->position, &vars->aim), moby->basis[0])) < 0.0f) {
                side = -1.0f;
            }
            vars->turn_speed = start;
            vars->side = side;
            vars->f784 = 1.5f;
            vars->fired = 0;
            func_L01_0050BE88(moby);
        }
        if (vars->target != 0) {
            vu0_q way = way_from(&moby->position, &vars->target->position);

            flatten(&way);
            if (on_side(vars, way, moby->basis[0])) {
                f32 step = dot(flat(vu0_sub_xyz(vars->target->position, vars->seen)), moby->basis[1]);
                f32 side = -1.0f;

                if (step > 0.0f) {
                    side = 1.0f;
                }
                if (side == vars->side && fabs_asm(step) > 0.025000002f) {
                    vars->turn_speed += 0.0003878509451f;
                } else {
                    vars->turn_speed -= 0.0003878509451f;
                }
            } else {
                vars->turn_speed -= 0.0003878509451f;
            }
        }
        vars->turn_speed = at_least(at_most(vars->turn_speed, fast), slow);
        vars->f85 = 2;
        if (vars->target != 0) {
            f32 far = (flat_length(vu0_sub_xyz(moby->position, vars->target->position)) + 0.025f) * 2.0f;
            vu0_q lead = vu0_add_xyz(vars->target->position,
                                     vu0_scale_xyz(vu0_sub_xyz(vars->target->position, vars->seen), vu0_float_x(far)));

            vars->lead = vu0_lerp_xyz(lead, vars->lead, vu0_const_x(0x3F733333));
            func_L01_005AB318(moby, angle_add(moby->turn[2], vars->side * vars->turn_speed));
        }
        if (moby->age < 80) {
            func_L01_0050A3A0(moby);
        } else if (moby->age == 80) {
            play(moby, 2, 10, 0.0f);
        } else if (moby->age > 120) {
            vars->drive &= ~0x20000;
            func_L01_0050B608(moby, 6, 1);
            func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.41887906f);
            let_go(moby, vars);
        }
        break;
    }
    case 6:
        if (enter_state(moby)) {
            s32 pose = 14;

            if (vars->throws <= 1) {
                pose = 6;
            }
            vars->pose = pose;
            func_L01_005A2D10(moby);
        }
        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        if (anim_passed_frame_mp(moby, 27.0f)) {
            vu0_q hand, way;
            vu0_q to, gap;
            f32 speed;

            moby_joint_world_position(moby, 0, &hand);
            func_L01_0050B2A0(moby, (f32)(s32)flat_length(vu0_sub_xyz(moby->position, vars->aim)) * 1.5f + 15.0f);
            to = vars->lob;
            gap = to;
            speed = throw_speed(flat_length(vu0_sub_xyz(hand, to)), 40.0f);
            way = vu0_resize_copy(vu0_sub_xyz(gap, moby->position), speed);
            speed = func_00474E20(hand, to, 0, speed, -0.004166667f);
            way = vu0_set_z(way, vu0_float_x(speed));
            way = vu0_scale_xyz(way, vu0_const_x(0x3F4CCCCD));
            func_L01_0050C020(moby, &hand, &way, 0, 1, 0.0055555557f, vars->f288);
        }
        if (moby->f55 & 2) {
            let_go(moby, vars);
            if (vars->throws < 2) {
                func_L01_0050B608(moby, 6, 0);
                vars->throws++;
            } else {
                if (func_L01_0050B658(moby, 14, 0) == 0) {
                    if (vars->fired == 0) {
                        vars->mood = 14;
                        func_L01_0050B4B8(moby, 2);
                        func_L01_0050AF48(moby, 0x11, -1, 0);
                    } else if (func_L01_0050B960(moby)) {
                        vars->mood = 14;
                        func_L01_0050AF48(moby, 0x11, -1, 0);
                    } else {
                        func_L01_0050AF48(moby, 14, -1, 0);
                    }
                }
                vars->throws = 0;
            }
        }
        break;
    case 7:
        if (enter_state(moby)) {
            vars->pose = 7;
            let_go(moby, vars);
        }
        vars->f85 = 2;
        vars->f6CC = vars->health;
        vars->f6A8 = 0;
        moby->f55 |= 0x10;
        vars->f734 = 0;
        vars->f738 = 0;
        func_L01_005AB390(moby, vars->aim);
        if (moby->f55 & 2) {
            moby_set_state(moby, 20, -1);
            play(moby, 14, 6, 0.0f);
            moby->f55 &= ~0x10;
        }
        break;
    case 20:
        if (enter_state(moby)) {
            s32 i;

            copy_frame(vars->frame, moby->basis);
            vars->place = moby->position;
            vars->ticks = 0;
            vars->f804 = rand_below(7);
            vars->tint = vars->color;
            moby->flags |= 0x300;
            vars->stretch = 1.0772f;
            vars->fade = 0.997427f;
            sound_play_class_on_moby(7, 0, moby, 0x2510);
            moby->f98 = 0;
            for (i = 0; i < 15; i++) {
                vars->hits[i] = 0;
            }
        }
        vars->stretch = undone(vars->stretch);
        stretch_model(moby, vars);
        vars->fade = undone(vars->fade);
        moby->f23 = rand_below((s32)(vars->fade * 128.0f));
        vars->tint = color_mix(0x80FF0000, vars->tint, 0.83f);
        set_tint(moby, vars->tint);
        if (moby->age > 30) {
            moby->flags |= 0x41;
            moby_set_state(moby, 21, -1);
        }
        break;
    case 21:
        vars->ticks++;
        func_L01_0050A5B8(moby, vars->f804);
        if (vars->ticks > vars->f804 * 12) {
            moby_set_state(moby, 22, -1);
        }
        break;
    case 22:
        if (enter_state(moby)) {
            vars->tint = 0x80FF0000;
            moby->flags |= 0x300;
            vars->fade = 0.0f;
            vars->stretch = 4.0f;
            sound_play_class_on_moby(5, 0, moby, 0x2510);
            moby->flags &= ~0x41;
            func_L01_0050BD98(moby);
        }
        vars->ticks++;
        func_L01_0050A5B8(moby, vars->f804);
        vars->stretch = lerp_float(1.0f, vars->stretch, 0.83f);
        stretch_model(moby, vars);
        vars->fade = lerp_float(1.0f, vars->fade, 0.83f);
        moby->f23 = rand_below((s32)(vars->fade * 128.0f));
        vars->tint = color_mix(vars->color, vars->tint, 0.83f);
        set_tint(moby, vars->tint);
        if (moby->age > 30) {
            func_004700B0(moby, ((u8 *)&vars->color)[0], ((u8 *)&vars->color)[1], ((u8 *)&vars->color)[2]);
            moby->f23 = 0x80;
            moby->size = full_size(moby);
            func_L01_0050AF48(moby, 8, -1, 0);
            moby->flags &= ~0x300;
            moby->f98 = moby->class_->f10;
        }
        break;
    case 8:
        vars->ticks++;
        func_L01_0050A5B8(moby, vars->f804);
        vars->f85 = 2;
        vars->f6CC = vars->health;
        func_L01_005AB390(moby, vars->aim);
        if (moby->age > 88) {
            moby_set_state(moby, 9, -1);
            play(moby, 15, 6, 0.0f);
        }
        break;
    case 9:
        vars->f6CC = vars->health;
        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        moby->f55 |= 0x10;
        if (moby->f55 & 2) {
            moby_set_state(moby, 13, -1);
            play(moby, 4, 10, 0.0f);
            moby->f67 = 1;
        }
        break;
    case 10:
        if (enter_state(moby)) {
            vars->pose = 10;
            func_L01_005A2D10(moby);
        }
        vars->f85 = 2;
        if (moby->f55 & 2) {
            moby_set_state(moby, 11, -1);
            play(moby, 11, 6, 0.0f);
            moby->f55 &= ~0x10;
            sound_play_moby(0x11, 0, moby);
            say_either(vars, 0x2ACF, 0x423, 0x2AD7, 0x42B);
        }
        break;
    case 11:
        vars->f85 = 2;
        if (moby->age < 26) {
            vu0_q mouth;

            vars->pose = 10;
            moby_joint_world_position(moby, 0, &mouth);
            mouth = vu0_add_xyz(mouth, vu0_scale_xyz(moby->basis[1], vu0_const_x(0x3F000000)));
            func_L01_0050AB10(&mouth, D_00222B50, 0.8f);
        } else {
            moby_set_state(moby, 12, -1);
            vars->pose = 7;
            play(moby, 12, 6, 0.0f);
            moby->f55 |= 0x10;
            func_L01_0050A810(moby);
        }
        break;
    case 12:
        vars->f85 = 2;
        if (moby->f55 & 2) {
            let_go(moby, vars);
            if (moby->stage == 4) {
                func_L01_0050B608(moby, 7, 0);
            } else {
                func_L01_0050B608(moby, 4, 0);
            }
        }
        break;
    case 19:
        if (enter_state(moby)) {
            func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.41887906f);
        }
        vars->f85 = 2;
        let_go(moby, vars);
        if (moby->f55 & 2) {
            func_L01_0050AE48(moby);
        }
        break;
    case 18:
        vars->f85 = 2;
        if (enter_state(moby)) {
            func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.41887906f);
            moby->f55 |= 0x10;
            let_go(moby, vars);
            vars->f6A8 = 1;
        } else if (moby->f55 & 2) {
            play(moby, 16, 15, 0.0f);
            moby_set_state(moby, 23, -1);
        }
        break;
    case 23:
        vars->f85 = 2;
        if (moby->age > 45 && vars->health <= (f32)D_00222730[moby->stage - 1]) {
            vars->health += 7.5f;
        }
        vars->glow_time = 3;
        func_L01_005AB390(moby, vars->aim);
        if (anim_passed_frame_mp(moby, 60.0f)) {
            func_L01_0050BF28(moby);
        }
        if (func_0046C060(moby) > 42.0f && func_0046C060(moby) < 80.0f) {
            func_L01_0050B3A0(moby);
        }
        if (moby->stage >= 1 && moby->stage <= 3 && vars->health >= (f32)D_00222730[moby->stage - 1] && (moby->f55 & 2)) {
            func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.41887906f);
            moby->stage++;
            func_L01_0050B608(moby, func_L01_0050ADF0(moby), 0);
        }
        break;
    case 13:
        vars->pose = 4;
        vars->f85 = 2;
        vars->f6CC = vars->health;
        func_L01_005AB390(moby, vars->aim);
        if (moby->f55 & 2) {
            moby->f67 = 0;
            func_L01_0050B608(moby, 4, 0);
        }
        break;
    case 14:
        if (enter_state(moby)) {
            let_go(moby, vars);
            vars->pose = func_L01_0050ADF0(moby);
        }
        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        if (moby->age > 120) {
            func_L01_0050B608(moby, func_L01_0050ADF0(moby), 0);
        }
        break;
    case 27:
        if (enter_state(moby)) {
            play(moby, 0x1A, 10, 0.0f);
            moby_set_state(moby, 0x1A, 5);
        }
        break;
    case 26:
        vars->f85 = 2;
        vars->f6A8 = 1;
        if (moby->f55 & 2) {
            func_L01_0050A110(moby, 0);
        }
        break;
    }
    if (moby->stage == 4 && vars->f6C8 == 0 && func_L01_00509D48(moby)) {
        vars->glow_time = 20;
    }
    if (timer_tick(&vars->glow_time) == 0) {
        callback_list_append(&draw_callbacks, func_L01_0050AA28, moby);
    }
    if (vars->glow_time != 0 && vars->glow == 0) {
        func_L01_0050BC88(moby);
        vars->glow = moby_spawn(0x2706, 0x80);
        if (vars->glow != 0) {
            func_0047B9B8(vars->glow, moby);
        }
        func_004DFF28(&vars->sound, moby, 14);
    }
    if (vars->glow_time == 0 && vars->glow != 0) {
        moby_delete(vars->glow);
        vars->glow = 0;
        stop_sound(moby, vars);
    }
    if (vars->glow != 0) {
        vars->glow->flags |= 0x41;
        vars->glow->position = moby->position;
    }
    if (vars->glow != 0 && vars->glow->f98 != 0) {
        vars->glow_ticks++;
        grown = part_of(vars->glow_ticks, 30.0f);
        vars->glow->size = vars->glow->class_->size * at_least(at_most(grown, 1.0f), 0.0f);
    } else {
        vars->glow_ticks = 0;
    }
    func_L01_00509E20(moby, 1);
    func_L01_00509E68(moby);
}
