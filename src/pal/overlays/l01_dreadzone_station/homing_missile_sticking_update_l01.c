/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    vu0_q way;     /* the direction it turns to */
    s32 mode;      /* 0 straight, 1 homing at a fixed speed */
    s32 frames;    /* points of the trail so far */
    s32 sound;
    Moby *target;
    vu0_q trail[4];
    s32 delay;     /* hundreds of frames before it turns to its target */
    u8 pad74[8];
    s32 damage;
    vu0_q goal;    /* where the target was when the missile came near */
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x46];
    u8 blink;
    u8 pad68[2];
    u16 age;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u16 class;
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[4];
};

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u16 class;
    u8 pad1C[0x14];
} Record;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
    u8 pad30[0x10];
    vu0_q normal;
} Hit;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

typedef struct {
    u8 pad0[0xE0];
    vu0_q chest;
    u8 padF0[0x2EF0 - 0xF0];
    Moby *moby;
} Player;

extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void damage_record_init_pal(void *, Moby *, s32, vu0_q, f32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void player_mobys_clear_collision(void);
extern void func_00474368(Moby *, s32, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void D_00505AF8(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 particle_spawn_streak(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void moby_delete_pal(Moby *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern Hit D_00242440;
extern vu0_q D_00242460;
extern Player *D_L01_0021E888;
extern Player *hero_pointers[];
extern s32 D_00222C50[2];
extern s32 draw_callbacks;
extern u8 *particle_texture_table[];
extern u8 *D_00298AB4[];

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    r = v;
    vu0_normalize(&r);
    return r;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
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

/* Moves a point. */
static __inline__ void move(vu0_q *point, const vu0_q *offset) {
    *point = vu0_add_xyz(*point, *offset);
}

/* The way from one place to another. */
static __inline__ vu0_q way_from(const vu0_q *to, const vu0_q *place) {
    vu0_q from = *place;

    return vu0_sub_xyz(*to, from);
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, const vu0_q *axis, f32 angle) {
    vu0_q unit = unit_of(*axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* Turns a vector around an axis. */
static __inline__ void turn_about(vu0_q *v, const vu0_q *axis, f32 angle) {
    vu0_q quat, in = *v;

    axis_quat(&quat, axis, angle);
    *v = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Three rows from three angles. */
static __inline__ void euler_rows(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    moby->basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Turns a vector round to its opposite. */
static __inline__ void turn_back(vu0_q *v) {
    *v = vu0_neg_xyz(*v);
}

/* Frames of 60 Hz as frames of 50 Hz. The steps count: in one expression the loop of the embers is short enough for the
 * second loop pass to move the 6 out of it, and the disc has it inside. */
static __inline__ s32 pal_frames(s32 n) {
    s32 frames = n;

    frames *= 5;
    frames += 2;
    frames /= 6;
    return frames;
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

/* Ends the sound of its flight. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = sound_from_handle(vars->sound);

    if (sound != 0 && moby == sound->moby && sound->active != 0) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
}

/* The place to fly to: a player's chest, or the target itself. */
static __inline__ void note_goal(Vars *vars) {
    if (vars->target == D_L01_0021E888->moby) {
        vars->goal = D_L01_0021E888->chest;
    } else if (hero_pointers[1] != 0 && vars->target == hero_pointers[1]->moby) {
        vars->goal = hero_pointers[1]->chest;
    } else {
        vars->goal = vars->target->position;
    }
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && ((s16)m->class == 0x186D || (s16)m->class == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line between two points and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_00242440.moby) && in_state(D_00242440.moby, 3)) {
            func_00474368(D_00242440.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Lets the missile stick where it hit and count down to its explosion. */
static __inline__ void stick(Moby *moby, Vars *vars) {
    stop_sound(moby, vars);
    moby->position = D_00242460;
    func_00474368(moby, 1, -1);
    sound_play_moby_pal(2, 0, moby);
}

/* Updates a homing missile: it leaves embers and a trail, turns to its target after a while, bounces off walls, and
 * sticks to what it hits near its target; there it blinks and blows up. */
void homing_missile_sticking_update_l01(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q joint;

    sound_keep_playing_on_moby(&vars->sound, moby, 1);
    if (moby->age >= 0x110) {
        stop_sound(moby, vars);
        sound_play_moby_pal(0, 0, moby);
        explosion_spawn(moby->position, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7,
                      0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_00222C50);
        moby_delete_pal(moby);
        return;
    }
    if (moby->state == 0) {
        vu0_q before;
        u8 *ember;

        moby_joint_world_position_pal(moby, 0, &joint);
        ember = particle_spawn_fading_ember(&joint, D_00222C50, 0x11, 0x60, 0x101010, rand_below_pal(0x28), 252000.02f,
                              rand_range_pal(500.0f, 1500.0f), 1.0f, 0.0f, 0.0f);
        if (ember != 0) {
            ember[2] = *D_00298AB4[0];
            ember[3] = 0x44;
        }
        if (moby->age > vars->delay * 100) {
            vu0_q way;

            if (vec_x(vars->goal) != 0.0f) {
                way = way_from(&vars->goal, &moby->position);
            } else if (vars->target == D_L01_0021E888->moby) {
                way = way_from(&D_L01_0021E888->chest, &moby->position);
            } else if (hero_pointers[1] != 0 && vars->target == hero_pointers[1]->moby) {
                way = way_from(&hero_pointers[1]->chest, &moby->position);
            } else {
                way = way_from(&vars->target->position, &moby->position);
            }
            if (flat_length(vu0_sub_xyz(moby->position, vars->target->position)) < 10.0f) {
                note_goal(vars);
            }
            vars->way = vector_lerp(vars->way, way, 0.1f);
        }
        if (moby->age >= 0x3D && vars->mode != 0) {
            vars->velocity = vector_lerp(vars->velocity, vars->way, 0.005f);
            if (length(vars->velocity) > 2.0000002f) {
                vars->velocity = vu0_resize_copy(vars->velocity, 2.0000002f);
            }
            if (vars->mode == 1) {
                vars->velocity = vu0_resize_copy(vars->velocity, 1.2f);
            }
        }
        before = moby->position;
        turn_about(&vars->velocity, &vars->way, 0.13962635f);
        moby->turn[1] = -math_atan2_pal(flat_length(vars->velocity), vu0_load_f(&((f32 *)&vars->velocity)[2]));
        moby->turn[2] = math_atan2_pal(vec_x(vars->velocity), vec_y(vars->velocity));
        moby->turn[0] = angle_add_pal(moby->turn[0], 0.13962635f);
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        {
            Record record;
            vu0_q way = unit_of(vars->velocity);

            damage_record_init_pal(&record, moby, 1, way, vars->damage);
            record.f18 = 1;
            record.f19 = 1;
            record.class = moby->class;
        }
        if (trace(&before, &moby->position, 2, moby->owner, 0)) {
            Hit *hit = &D_00242440;

            if (hit->moby != 0) {
                if ((u16)(hit->moby->class - 0x199A) >= 3) {
                    stick(moby, vars);
                }
            } else {
                vars->velocity = vector_reflect_off_plane(vars->velocity, hit->normal);
                moby->age = 4;
                {
                    vu0_q direction = hit->normal;
                    vu0_q position = hit->point;
                    vu0_q still;
                    vu0_q start, velocity, base;
                    u8 *glow;
                    s32 count;
                    s32 i;

                    still = vu0_zero_r();
                    glow = particle_spawn_size_color_blend(&position, &still, pal_frames(rand_int_pal(3, 4)), rand_int_pal(-2, 2), 0x7F4055BF, 0x7F4055BF,
                                         105000.0f, 21000.0f, 0.0f, 0);
                    if (glow != 0) {
                        glow[3] = 0x48;
                        glow[2] = particle_texture_table[0x1D][1];
                    }
                    count = rand_int_pal(3, 5);
                    base = direction;
                    base = vu0_scale_xyz(base, vu0_float_x(rand_range_pal(4.0f, 15.0f) * 0.020000001f));
                    base = vu0_add_z(base, vu0_const_x(0x3D75C290));
                    for (i = 0; i < count; i++) {
                        f32 x = rand_range_pal(-3.0f, 3.0f) * 0.020000001f;
                        f32 y = rand_range_pal(-3.0f, 3.0f) * 0.020000001f;
                        f32 z = rand_range_pal(-3.0f, 3.0f) * 0.020000001f;
                        vu0_q offset = pcpyld_asm(vu0_z_float_q(z), vu0_xy_mixed(x, y));

                        if (dot(offset, direction) > 0.0f) {
                            turn_back(&offset);
                        }
                        velocity = vu0_add_xyz(base, offset);
                        vector_random_speed_pal(&start, 0.0f, 0.1f);
                        move(&start, &position);
                        particle_spawn_streak(&start, &velocity, pal_frames(rand_int_pal(30, 60)) & 0xFF, 0x804065FF, 2, 0.0072000003f, 0.0f);
                    }
                }
                if (flat_length(vu0_sub_xyz(moby->position, vars->target->position)) < 6.0f) {
                    stick(moby, vars);
                }
                if (flat_length(vu0_sub_xyz(moby->position, vars->goal)) < 6.0f) {
                    stick(moby, vars);
                }
            }
        }
        {
            vu0_q last = joint;
            vu0_q *place;
            s32 i;

            for (i = 3; i > 0; i--) {
                place = &vars->trail[i - 1];
                place[1] = place[0];
            }
            vars->trail[0] = last;
        }
        vars->frames++;
        if (vars->frames >= 4) {
            callback_list_append_pal(&draw_callbacks, D_00505AF8, moby);
        }
    } else if (moby->state == 1) {
        if (enter_state(moby)) {
            vu0_q push;

            moby->turn[1] = 0.7853982f;
            euler_rows(moby, moby->turn);
            push = vu0_resize_own(vu0_from_quad(moby->basis[0]), -0.5f);
            moby->position = vu0_add_xyz(moby->position, push);
        }
        if (moby->age >= 0x26) {
            f32 size = 1.5f;

            sound_play_moby_pal(0, 0, moby);
            explosion_spawn(moby->position, size, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7,
                          0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          *(vu0_q *)D_00222C50);
            moby_damage_sphere(moby, moby->position, 1, 0, size, vars->damage, 1.0f, 1, 0);
            moby_delete_pal(moby);
            return;
        }
        if (moby->blink == 0) {
            moby->blink = 0x32;
        }
        if (moby->blink % 17 > 8 || moby->blink < 7) {
            moby_set_rgb_pal(moby, 0xC8, 0x40, 0x40);
        } else {
            moby_set_rgb_pal(moby, 0x7F, 0x7F, 0x7F);
        }
        if (moby->blink == 1) {
            moby_set_rgb_pal(moby, 0x7F, 0x7F, 0x7F);
        }
        moby->blink--;
    }
    moby->age++;
}
