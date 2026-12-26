/* cflags: @divpad -G16 -ffast-math -fno-strict-aliasing -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    s32 count;
    s32 pad4[3];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
} Target;

typedef struct {
    u8 pad0[0x2DF4];
    Moby *f2DF4;
    u8 pad2DF8[0x2E20 - 0x2DF8];
    f32 health;
    u8 pad2E24[0x2F24 - 0x2E24];
    f32 max_health;
} Player;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 mode_flags;
    u8 pad36[0x54 - 0x36];
    u8 f54;
    u8 anim_flags;
    u8 pad56[0x67 - 0x56];
    u8 f67;
    u8 previous_state;
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    Vars *pvars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
    f32 yaw;
};

struct Vars {
    u8 pad0[0x50];
    f32 health;
    s32 f54;
    u8 f58;
    u8 pad59[2];
    u8 f5B;
    u8 pad5C[0x104 - 0x5C];
    Moby *f104;
    Moby *body_moby;
    u8 pad10C[0x134 - 0x10C];
    u8 debris_list[0x84];
    f32 f1B8;
    u8 pad1BC[8];
    Moby *target_moby;
    u8 pad1C8[0x208 - 0x1C8];
    f32 f208;
    u8 pad20C[0x258 - 0x20C];
    f32 f258[2];
    f32 f260[4];
    s32 f270;
    s32 f274;
    s32 f278;
    f32 f27C;
    Target *f280;
    u8 pad284[0x308 - 0x284];
    f32 target_yaw;
    f32 f30C;
    f32 turn_step;
    f32 turn_braking;
    f32 max_turn_speed;
    u8 pad31C[0x32C - 0x31C];
    f32 f32C;
    s32 f330;
    s32 is_watched;
    u8 pad338[8];
    vu0_q aim_point;
    u8 pad350[0x364 - 0x350];
    f32 sweep_speed;
    u8 pad368[0x380 - 0x368];
    f32 sweep_end_yaw;
    s32 sound_handle;
    s32 f388;
    s32 throw_timer;
    s32 throw_index;
    s32 thrown_count;
    u8 pad398[0x3A4 - 0x398];
    s32 f3A4;
    s32 f3A8;
    s32 f3AC;
    vu0_q f3B0;
    s32 f3C0;
    s32 f3C4;
    u8 pad3C8[0x3E0 - 0x3C8];
    Moby *f3E0;
    s32 f3E4;
    s32 f3E8;
    s32 f3EC;
    s32 f3F0;
};

s32 D_002221C8 = 0;
s32 beam_brightness = 0;
s32 control_boss_light = 0;
s32 D_002221F0 = 0;
f32 control_boss_beam_aim_blend[1] = {0.0f};
vu0_q D_00223760 = 0;
s32 D_00223770 = 0;
vu0_q D_00223780 = 0;
s32 D_00223790 = 0;

extern s32 game_frame_count;
extern s32 draw_callbacks;
extern s32 D_002225A0;
extern vu0_q control_boss_arena_center;
extern Player *hero_list[];
extern f32 D_0039A9D0[6][16];
extern f32 D_0039ACD0[6][16];
extern s32 control_boss_thrown_debris_classes[];
extern s32 control_boss_thrown_debris_classes_form_three[];

extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 point_light_add(const void *, f32, f32, f32, f32, f32);
extern void point_light_remove(u32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_approach_accel_pal(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 anim_passed_frame_mp(Moby *, f32);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, s32, s32, s32, f32, s32);
extern void moby_set_phase(Moby *, s32);
extern Moby *control_boss_pick_side_moby(s32, const vu0_q *, f32);
extern void control_boss_send_moby_to_point(Moby *, vu0_q *);
extern s32 func_L15_004CDE08(Moby *);
extern void func_L15_004CDE80(Moby *, vu0_q *, Moby *, f32);
extern void control_boss_say_general(Moby *, s32);
extern void control_boss_say_player_hurt(Moby *);
extern void control_boss_say_new_attack(Moby *);
extern void control_boss_say_state_ten(Moby *);
extern void control_boss_say_periodic(Moby *);
extern void func_L15_004DF1B8(Moby *, u16, f32);
extern void control_boss_init_motion_params(Moby *);
extern void control_boss_cache_players(Moby *);
extern void beam_gun_arcs_queue(Moby *, f32);
extern void beam_gun_beams_fire(Moby *, f32);
extern void control_boss_release_effects(Moby *);
extern s32 control_boss_pick_next_attack(Moby *, s32);
extern Path *control_boss_get_target_spline(Moby *);
extern void control_boss_set_anim(Moby *, s32, s32, s32);
extern s32 func_L15_004E5580(Moby *);
extern f32 func_L15_004E55B0(Moby *, f32, f32);
extern void control_boss_side_glow_draw(void *);
extern s32 func_L15_004E6A90(Moby *, s32, vu0_q *, vu0_q *);
extern Moby *control_boss_activate_reserve_moby(Moby *, Moby *, s32, const vu0_q *, const vu0_q *);
extern void group_ring_link(s32);
extern void homing_shot_spawn(Moby *, vu0_q *, vu0_q *, vu0_q *, f32, f32, f32, s32, s32);
extern s32 spinning_debris_spawn(vu0_q *, vu0_q *, vu0_q *, s32, void *);

static __inline__ s32 state_entered(Moby *m) {
    s32 r;
    s32 first = (m->fBE & 1) == 0;
    if (first) {
        m->fBE |= 1;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static __inline__ s32 step_entered(Moby *m) {
    s32 r;
    if (!(m->fBE & 0x20)) {
        m->fBE |= 0x20;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static __inline__ Moby *root8(Moby *m) {
    Moby *p;
    p = m->parent; if (p != 0) { m = p->parent; if (m != 0) { p = m->parent; if (p != 0) { m = p->parent; if (m != 0) { p = m->parent; if (p != 0) { m = p->parent; if (m != 0) { p = m->parent; if (p != 0) { m = p->parent; if (m == 0) m = p; } } else m = p; } } else m = p; } } else m = p; }
    return m;
}

static __inline__ f32 ratio(s32 n, f32 d) {
    return (f32)n / d;
}

/* The heading from one point to another. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    f32 x = vec_x(to) - vec_x(from);
    f32 y = vec_y(to) - vec_y(from);
    return math_atan2_pal(x, y);
}

static __inline__ void vec_copy(vu0_q *out, vu0_q in) {
    *out = in;
}

static __inline__ void vec_add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r;
    __asm__("vadd.xyz %0, %0, %2" : "=j"(r) : "0"(*a), "j"(*b));
    *out = r;
}

static __inline__ void set_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q v = vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b)));
    vu0_q root;

    __asm__("vsqrt Q, %0x" : : "j"(v));
    saved[0] = v;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 distance_xy_squared(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b)));
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Sets xyz of a vector to a direction in the ground plane times a length. */
static __inline__ void set_polar(vu0_q *v, f32 angle, f32 length) {
    f32 r[2];
    s32 vf15;

    vu0_sin_cos(angle, r, vf15);
    *v = copy_xyz(*v, vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0)));
}

static __inline__ void set_xyz(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z));
}

/* a x b, w from old. One asm per instruction; acc stands for ACC, as in vu0_turn. */
static __inline__ vu0_q cross_split_xyz(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;

    return vu0_cross_acc(old, a, b, acc);
}

/* The direction square to v in the ground plane. */
static __inline__ vu0_q side_of(vu0_q v) {
    vu0_q axis[2];
    vu0_q up = vu0_rotated_axis();
    axis[0] = up;
    return cross_split_xyz(v, up, v);
}

static __inline__ vu0_q resize_side(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(v);
    sum = vu0_sum_xyz(product, weight);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/* v turned by the three rows of m, w = 1. One asm per instruction; acc stands for ACC, as in vu0_turn. */
static __inline__ vu0_q turn_xyz(vu0_q v, const vu0_q *m) {
    return vu0_turn_xyz(v, m);
}

static __inline__ void rotate_xyz(vu0_q *out, const vu0_q *in, const vu0_q *m) {
    *out = turn_xyz(*in, m);
}

static __inline__ void rotate(vu0_q *out, const vu0_q *in, const vu0_q *m) {
    *out = vu0_turn(*in, m);
}

/* v with its xy part scaled to a length. flags stands for the flags that vmulq writes. */
static __inline__ vu0_q resize_xy(vu0_q v, f32 length) {
    return vu0_resize_xy(&v, length);
}

#define ANIM(anim, blend)                       \
    if (m->f54 != (anim)) {                     \
        func_00474148(m, (anim), (blend), 0.0f); \
    }

#define NOTIFY(id, slot) func_004E3078((id), (slot), m, 0, 0x260B)

/* Per-frame update of the boss in forms 1 and 3: reacts to players losing health, then runs the
   attack of the current state, from beam sweeps and shots to throwing objects and firing at the
   ground. */
void control_boss_update_attacks(Moby *m) {
    Vars *s = m->pvars;
    s32 i;
    Player *p;
    f32 turn;

    math_approach(s->f260, 0.0f, 0.01986755f);
    control_boss_say_periodic(m);
    for (i = 0, p = hero_list[0]; i < 10; i++, p = hero_list[i]) {
        if (p != 0) {
            f32 t;
            if (i >= 3) {
                break;
            }
            t = p->health / p->max_health;
            if (t + 0.1f < s->f258[i] && p->f2DF4 != 0 && root8(p->f2DF4)->class_id == 0x2606) {
                s->f258[0] = 0.0f;
                s->f258[1] = 0.0f;
                control_boss_say_player_hurt(m);
            } else if (s->f258[i] < t) {
                s->f258[i] = t;
            }
        }
    }

    switch (m->state) {
    case 0: {
        s32 next;
        s32 time;
        if (state_entered(m)) {
            control_boss_say_general(m, 0);
            control_boss_set_anim(m, 0, 0, 8);
        }
        control_boss_cache_players(m);
        control_boss_init_motion_params(m);
        if (D_002221C8 != 0) {
            f32 half = (f32)(s->f54 >> 1);
            s->health = s->health > half ? half : s->health;
        }
        time = (s32)func_L15_004E55B0(m, 10.0f, 60.0f);
        if (m->state_frames < (time * 5 + 2) / 6) {
            break;
        }
        if (m->state_type == 1 && s->health <= (f32)(s->f54 >> 1)) {
            func_00474368(m, 0, 2);
            break;
        }
        next = control_boss_pick_next_attack(m, 1);
        if (next == 6 || next == 3) {
            control_boss_light = point_light_add(&m->position, 0.0001f, 0.0f, 0.0f, 0.0f, 0.0f);
            D_002221F0 = 0;
        }
        func_00474368(m, next, -1);
        break;
    }
    case 3:
    case 6:
        s->turn_step = 0.010053097f;
        s->turn_braking = 0.010053097f;
        s->max_turn_speed = 0.50265485f;
        if (state_entered(m)) {
            func_L15_004DF1B8(m, 0, -1.0f);
            m->f67 = 0;
            if (m->state == 6) {
                control_boss_set_anim(m, 0x1A, 0, 8);
                s->body_moby->anim_flags |= 0x10;
            } else {
                ANIM(6, 8);
                m->anim_flags |= 0x10;
            }
        }
        turn = 0.34906584f;
        if (m->f54 == 6 || s->body_moby->f54 == 0xD) {
            f32 a = heading(m->position, s->target_moby->position);
            {
                f32 k;
                f32 d = angle_sub_pal(m->yaw, a);
                if (d > 0.0f) {
                    k = turn;
                } else {
                    k = -turn;
                }
                s->target_yaw = angle_add_pal(k, a);
            }
            if (m->anim_flags & 2) {
                if (s->sound_handle == -1) {
                    s->sound_handle = NOTIFY(0x1A, 4);
                }
                if (m->state == 3) {
                    ANIM(7, 0);
                } else {
                    control_boss_set_anim(m, 0x1B, 0, 8);
                }
                m->state_frames = 0;
                control_boss_release_effects(m);
                beam_brightness = 0;
                control_boss_beam_aim_blend[0] = 0.0f;
            }
        }
        if (m->f54 == 7 || s->body_moby->f54 == 0xE) {
            f32 a;
            f32 t;
            if (anim_passed_frame_mp(m, 22.0f)) {
                NOTIFY(0x1C, 0);
            }
            a = heading(m->position, s->target_moby->position);
            {
                f32 k;
                f32 d = angle_sub_pal(m->yaw, a);
                if (d > 0.0f) {
                    k = turn;
                } else {
                    k = -turn;
                }
                s->target_yaw = angle_add_pal(k, a);
            }
            t = ratio(m->state_frames, 100.0f);
            if (m->state_type == 1) {
                t = t * t;
            } else {
                t = t * (t * t);
            }
            t = t < 1.0f ? t : 1.0f;
            t = t > 0.0f ? t : 0.0f;
            beam_gun_arcs_queue(m, t);
            if (s->f330 != 0 && s->is_watched != 0) {
                s->f330 = 0;
            }
            if (t >= 1.0f) {
                if (m->state == 3) {
                    ANIM(8, 0);
                    m->anim_flags |= 0x10;
                } else {
                    control_boss_set_anim(m, 0x1C, 0, 4);
                    s->body_moby->anim_flags |= 0x10;
                }
            }
        }
        if (m->f54 == 8 || s->body_moby->f54 == 0xF) {
            f32 a = heading(m->position, s->target_moby->position);
            f32 t;
            {
                f32 k;
                f32 d = angle_sub_pal(m->yaw, a);
                if (d > 0.0f) {
                    k = turn;
                } else {
                    k = -turn;
                }
                s->target_yaw = angle_add_pal(k, a);
            }
            beam_gun_arcs_queue(m, 1.0f);
            t = control_boss_beam_aim_blend[0] + 0.05f;
            t = t < 1.0f ? t : 1.0f;
            control_boss_beam_aim_blend[0] = t > 0.0f ? t : 0.0f;
            if (s->f330 != 0 && s->is_watched != 0) {
                s->f330 = 0;
            }
            if (m->anim_flags & 2) {
                s32 row;
                s32 j;
                NOTIFY(0x22, 0);
                sound_stop_handle(s->sound_handle);
                s->sound_handle = NOTIFY(0x1D, 4);
                if (m->state == 3) {
                    ANIM(9, 0);
                } else {
                    control_boss_set_anim(m, 0x1D, 0, 4);
                }
                m->state_frames = 0;
                control_boss_release_effects(m);
                s->sweep_speed = 0.0f;
                control_boss_beam_aim_blend[0] = 0.0f;
                for (row = 0; row < 6; row++) {
                    for (j = 0; j < 16; j++) {
                        if (row >= 2) {
                            D_0039A9D0[row][j] = rand_range_pal(-3.1415927f, 3.1415927f);
                            D_0039ACD0[row][j] = rand_range_pal(0.37699115f, 0.7539823f);
                        } else {
                            D_0039A9D0[row][j] = 0.0f;
                            D_0039ACD0[row][j] = 0.0f;
                        }
                    }
                }
            }
        }
        if (m->f54 == 9 || s->body_moby->f54 == 0x10) {
            s32 done = 0;
            f32 dist = distance_xy(&m->position, &s->target_moby->position);
            f32 a = heading(m->position, s->target_moby->position);
            f32 limit = math_atan2_pal(dist, 0.120000005f);
            f32 delta = angle_sub_pal(s->target_yaw, a);

            if (s->sweep_speed == 0.0f) {
                s->sweep_end_yaw = angle_add_pal(angle_add_pal(s->target_yaw, -delta), -delta);
            }
            angle_approach_accel_pal(&s->target_yaw, &s->sweep_speed, 0, s->sweep_end_yaw, 0.00041887906f, 0.00041887906f, limit);
            if (angle_distance(s->target_yaw, s->sweep_end_yaw) < 0.017453292f) {
                if (m->f67 == 0) {
                    s->sweep_end_yaw = angle_add_pal(angle_add_pal(s->target_yaw, -delta), -delta);
                    m->f67 = 1;
                } else {
                    done = 1;
                }
            }
            s->f330 = 0;
            set_polar(&s->aim_point, m->yaw, dist + 2.0f);
            vec_add(&s->aim_point, &s->aim_point, &m->position);
            set_z(&s->aim_point, vu0_float_x(vu0_lane_z(control_boss_arena_center)));
            beam_gun_beams_fire(m, 1.0f);
            math_approach(&control_boss_beam_aim_blend[0], 1.0f, 0.1f);
            if (done) {
                sound_stop_handle(s->sound_handle);
                s->sound_handle = -1;
                control_boss_release_effects(m);
                D_002221F0 = 1;
                if (control_boss_light != 0) {
                    point_light_remove(control_boss_light);
                    control_boss_light = 0;
                }
                func_00474368(m, 0, -1);
            }
        }
        break;
    case 2:
    case 5:
        if (state_entered(m)) {
            ANIM(1, 8);
            func_L15_004DF1B8(m, 5, 2.0f);
            moby_set_phase(m, 0);
            control_boss_say_new_attack(m);
            s->f388 = 0;
        }
        s->target_yaw = heading(m->position, s->target_moby->position);
        switch (m->f67) {
        case 0:
            if (s->f32C != 0.0f) {
                moby_set_phase(m, 1);
                m->state_frames = 0;
            }
            break;
        case 1:
            if (step_entered(m)) {
                if (m->state_type == 3) {
                    NOTIFY(0xE, 0);
                    control_boss_set_anim(m, 0x16, 0, 8);
                    s->body_moby->anim_flags |= 0x10;
                } else {
                    ANIM(2, 8);
                    m->anim_flags |= 0x10;
                }
            }
            if (func_L15_004E5580(m)) {
                if (m->state_type == 3) {
                    control_boss_set_anim(m, 0x18, 0, 8);
                } else {
                    ANIM(4, 8);
                }
                s->throw_index = 0;
                moby_set_phase(m, 2);
            }
            break;
        case 2:
            if (s->throw_index < 6) {
                if ((m->anim_flags & 2) || step_entered(m) || timer_tick_pal(&s->throw_timer)) {
                    vu0_q target;
                    vu0_q pos;
                    vu0_q dir;
                    vu0_q joint[4];
                    s32 kind;
                    Path *path;

                    if (m->state_type == 3) {
                        kind = control_boss_thrown_debris_classes_form_three[s->throw_index % 6];
                    } else {
                        kind = control_boss_thrown_debris_classes[s->throw_index % 6];
                    }
                    path = control_boss_get_target_spline(m);
                    vec_copy(&target, *(path->points + s->throw_index % path->count));
                    set_z(&target, vu0_load_x(s->f1B8));
                    s->throw_index++;
                    moby_joint_world_position_pal(m, 6, &pos);
                    moby_joint_world_matrix_pal(m, 6, joint);
                    vec_copy(&dir, joint[1]);
                    if (spinning_debris_spawn(&pos, &dir, &target, kind, s->debris_list)) {
                        s->thrown_count++;
                        if (m->state_type == 3) {
                            control_boss_set_anim(m, 0xD, 0, 8);
                            s->throw_timer = 25;
                        } else {
                            NOTIFY(0x1F, 0);
                            ANIM(5, 17);
                            s->throw_timer = 100;
                        }
                    }
                }
            } else {
                moby_set_phase(m, 3);
            }
            break;
        case 3: {
            f32 lost;
            f32 limit;
            if (step_entered(m)) {
                control_boss_say_general(m, 1);
                if (m->state_type == 3) {
                    NOTIFY(8, 0);
                    func_L15_004DF1B8(m, 6, 4.0f);
                    control_boss_set_anim(m, rand_below_pal(2) ? 0xE : 0xF, 0, 8);
                } else {
                    func_L15_004DF1B8(m, 6, 4.0f);
                    ANIM(1, 8);
                }
                moby_set_anim(s->f104, 1, 7, 0.0f);
                m->state_frames = 0;
                s->f27C = s->health;
            }
            if (m->state_type == 3 && m->state_frames == 25) {
                NOTIFY(5, 0);
            }
            lost = (s->f27C - s->health) /
                (f32)s->f54;
            limit = func_L15_004E55B0(m, 0.01f, 0.07f);
            if (m->state_frames > 1500 || (m->state_frames > 250 && s->thrown_count < 2) || limit < lost) {
                moby_set_anim(s->f104, 0, 7, 0.0f);
                func_00474368(m, 0, -1);
            }
            break;
        }
        }
        break;
    case 4:
    case 7:
        if (state_entered(m)) {
            ANIM(1, 8);
            func_L15_004DF1B8(m, 5, 4.0f);
            moby_set_phase(m, 0);
            s->f3AC = 0;
            s->f208 = rand_below_pal(2) ? 1.0f : -1.0f;
        }
        s->target_yaw = heading(m->position, s->target_moby->position);
        switch (m->f67) {
        case 0:
            if (s->f32C != 0.0f) {
                moby_set_phase(m, 2);
                s->f3B0 = 0;
                s->f208 = -s->f208;
                s->f3A8 = 0;
            }
            break;
        case 2: {
            vu0_q pos;
            vec_copy(&pos, m->position);
            set_z(&pos, vu0_load_x(s->f1B8));
            if (distance_xy_squared(&s->f3B0, &pos) >= 16.0f && func_L15_004E6A90(m, s->f270, &m->position, &pos)) {
                s->f3B0 = pos;
                s->f3A4++;
                s->f3A8++;
            }
            if (s->f32C != 0.0f || s->f3A8 >= 6) {
                moby_set_phase(m, 3);
            }
            break;
        }
        case 3: {
            f32 lost;
            f32 limit;
            if (step_entered(m)) {
                s->f3AC++;
                m->state_frames = 0;
                s->f27C = s->health;
            }
            lost = (s->f27C - s->health) /
                (f32)s->f54;
            limit = func_L15_004E55B0(m, 0.01f, 0.07f);
            if (m->state_type == 1 && s->health <= (f32)(s->f54 >> 1)) {
                func_00474368(m, 0, -1);
            } else if (s->f3AC < 3) {
                if (m->state_frames > 150) {
                    moby_set_phase(m, 0);
                }
            } else if (m->state_frames > 1500 || (m->state_frames > 250 && s->f3A4 < 2) || limit < lost) {
                func_00474368(m, 0, -1);
            }
            break;
        }
        }
        break;
    case 8:
        if (state_entered(m)) {
            ANIM(1, 8);
            func_L15_004DF1B8(m, 5, 2.0f);
            moby_set_phase(m, 0);
        }
        s->target_yaw = heading(m->position, s->target_moby->position);
        switch (m->f67) {
        case 0:
            if (s->f32C != 0.0f) {
                moby_set_phase(m, 1);
            }
            break;
        case 1:
            if (step_entered(m)) {
                NOTIFY(0xE, 0);
                control_boss_set_anim(m, 0x16, 0, 8);
                m->state_frames = 0;
            }
            if (m->state_frames > 50) {
                moby_set_phase(m, 2);
            }
            break;
        case 2:
            if (step_entered(m)) {
                control_boss_set_anim(m, 0x18, 0, 8);
                m->state_frames = 0;
            }
            if (m->state_frames == 8) {
                s32 n = rand_int_pal(5, 10);
                for (i = 0; i < n; i++) {
                    Vector from;
                    Vector to;
                    vu0_q forward;
                    f32 x, y, z;

                    x = rand_range_pal(0.0f, 1.0f);
                    y = rand_range_signed_pal(0.0f, 1.0f);
                    z = rand_range_signed_pal(0.0f, 1.0f);
                    set_xyz(&from.q, x, y, z);
                    x = rand_range_signed_pal(0.0f, 5.0f);
                    y = rand_range_signed_pal(0.0f, 5.0f);
                    z = rand_range_signed_pal(0.0f, 5.0f);
                    set_xyz(&to.q, x, y, z);
                    forward = s->body_moby->basis[0];
                    rotate_xyz(&from.q, &from.q, s->body_moby->basis);
                    rotate_xyz(&to.q, &to.q, s->body_moby->basis);
                    forward = resize_xy(forward, 12.0f);
                    vec_add(&from.q, &from.q, &s->body_moby->position);
                    {
                        vu0_q reach = vu0_add_xyz(s->body_moby->position, forward);
                        vec_add(&to.q, &to.q, &reach);
                    }
                    if (control_boss_activate_reserve_moby(m, s->target_moby, s->f274, &from.q, &to.q)) {
                        s->f3F0++;
                    }
                }
                group_ring_link(s->f274);
            }
            if (m->state_frames > 25) {
                moby_set_phase(m, 3);
            }
            break;
        case 3: {
            f32 lost;
            f32 limit;
            if (step_entered(m)) {
                NOTIFY(8, 0);
                control_boss_set_anim(m, 0xD, 0, 17);
                m->state_frames = 0;
                s->f27C = s->health;
            }
            if (m->state_frames == 25) {
                NOTIFY(5, 0);
            }
            lost = (s->f27C - s->health) /
                (f32)s->f54;
            limit = func_L15_004E55B0(m, 0.01f, 0.07f);
            if (m->state_frames > 1500 || (m->state_frames > 250 && s->f3F0 < 2) || limit < lost) {
                func_00474368(m, 0, -1);
            }
            break;
        }
        }
        break;
    case 9: {
        vu0_q joint[4];
        if (state_entered(m)) {
            func_L15_004DF1B8(m, 5, 2.0f);
            moby_set_phase(m, 0);
            s->f3E8 = 3;
        }
        s->target_yaw = heading(m->position, s->target_moby->position);
        switch (m->f67) {
        case 0:
            if (step_entered(m)) {
                control_boss_set_anim(m, 0xD, 0, 8);
            }
            if (s->f32C != 0.0f) {
                s->f3E0 = control_boss_pick_side_moby(s->f278, &m->position, m->yaw);
                if (s->f3E0 != 0) {
                    moby_set_phase(m, 1);
                } else {
                    func_00474368(m, 0, -1);
                }
            }
            break;
        case 1: {
            vu0_q hand;
            if (step_entered(m)) {
                s->f3E4 = angle_sub_pal(heading(m->position, s->f3E0->position), m->yaw) > 0.0f;
                NOTIFY(4, 0);
                control_boss_set_anim(m, s->f3E4 ? 0x28 : 0x23, 0, 12);
                s->target_yaw = heading(m->position, s->f3E0->position);
                s->target_yaw = angle_add_pal(s->target_yaw, s->f3E4 ? -1.5707964f : 1.5707964f);
                m->state_frames = 0;
            }
            s->turn_step = 0.02792527f;
            s->max_turn_speed = 0.69813174f;
            s->turn_braking = 0.02792527f;
            moby_joint_world_position_pal(s->body_moby, s->f3E4 ? 9 : 8, &hand);
            callback_list_append_pal(&draw_callbacks, control_boss_side_glow_draw, m);
            control_boss_send_moby_to_point(s->f3E0, &hand);
            if (func_L15_004CDE08(s->f3E0)) {
                s->f3E0->mode_flags |= 2;
                moby_set_phase(m, 2);
            }
            break;
        }
        case 2:
            if (step_entered(m)) {
                s->f3E4 = angle_sub_pal(heading(m->position, s->f3E0->position), m->yaw) > 0.0f;
                control_boss_set_anim(m, s->f3E4 ? 0x29 : 0x24, 0, 4);
                s->target_yaw = heading(m->position, s->target_moby->position);
                m->state_frames = 0;
            }
            moby_joint_world_matrix_pal(s->body_moby, s->f3E4 ? 9 : 8, joint);
            s->f3E0->position = joint[3];
            if (s->body_moby->anim_flags & 2) {
                moby_set_phase(m, 3);
            }
            break;
        case 3:
            if (step_entered(m)) {
                control_boss_set_anim(m, s->f3E4 ? 0x2B : 0x26, 0, 4);
                s->body_moby->anim_flags |= 0x10;
                s->target_yaw = heading(m->position, s->target_moby->position);
            }
            if (s->f3E0 != 0) {
                moby_joint_world_matrix_pal(s->body_moby, s->f3E4 ? 9 : 8, joint);
                s->f3E0->position = joint[3];
                if (m->state_frames > 5) {
                    vu0_q goal;
                    vu0_q side;
                    vu0_q step;
                    vu0_q d;
                    s->f3E0->mode_flags &= ~2;
                    vec_copy(&goal, s->target_moby->position);
                    step = side_of(vu0_sub_xyz(goal, m->position));
                    step = resize_side(step, 3.0f);
                    side = step;
                    step = side; /* FAKEMATCH: a copy of an equal value; it keeps side a variable of its own on the stack, which cse would join with step. */
                    if (rand_below_pal(2)) {
                        vec_add(&goal, &goal, &side);
                    } else {
                        goal = vu0_sub_xyz(goal, step);
                    }
                    d = vu0_sub_xyz(m->position, goal);
                    d = vu0_set_z(d, vu0_const_x(0));
                    d = vu0_scale_xyz(d, vu0_const_x(0x3DCCCCCD));
                    vec_add(&goal, &goal, &d);
                    func_L15_004CDE80(s->f3E0, &goal, s->body_moby, (f32)s->f5B);
                    s->f3E0 = 0;
                }
            }
            if (s->body_moby->anim_flags & 2) {
                moby_set_phase(m, 4);
            }
            break;
        case 4:
            if (step_entered(m)) {
                control_boss_set_anim(m, 0xD, 0, 12);
                m->state_frames = 0;
            }
            if (m->state_frames != 0) {
                if (--s->f3E8 <= 0) {
                    func_00474368(m, 0, -1);
                } else {
                    moby_set_phase(m, 0);
                }
            }
            break;
        }
        break;
    }
    case 10:
        if (state_entered(m)) {
            ANIM(1, 8);
            func_L15_004DF1B8(m, 5, 2.0f);
            s->f208 = 0.0f;
            control_boss_say_state_ten(m);
            moby_set_phase(m, 0);
        }
        s->target_yaw = heading(m->position, s->target_moby->position);
        switch (m->f67) {
        case 0:
            if (step_entered(m)) {
                control_boss_set_anim(m, 0x1F, 0, 8);
                m->state_frames = 0;
            }
            if (s->body_moby->anim_flags & 2) {
                moby_set_phase(m, 1);
            }
            break;
        case 1:
            if (step_entered(m)) {
                control_boss_set_anim(m, 0x20, 0, 4);
                if (s->f3C4 == -1) {
                    s->f3C4 = NOTIFY(0x21, 4);
                }
                m->state_frames = 0;
            }
            if (game_frame_count % 20 == 0) {
                vu0_q point;
                f32 height;
                f32 length = rand_range_pal(0.0f, 3.0f);
                set_polar(&point, rand_angle_pal(), length);
                if (rand_below_pal(5) == 0) {
                    vu0_q ahead = vu0_scale_xyz(s->f280->f150, vu0_const_x(0x42C80000));
                    point = vu0_add_xyz(vu0_add_xyz(point, s->target_moby->position), ahead);
                } else {
                    vec_add(&point, &point, &s->target_moby->position);
                }
                height = collision_ground_height(point, 0, 0, 0.5f, 32.0f);
                if (height != 0.0f) {
                    vu0_q joint[4];
                    vu0_q dir;
                    vu0_q *aim;
                    set_z(&point, vu0_float_x(height + 0.125f));
                    s->f3C0 = !s->f3C0;
                    moby_joint_world_matrix_pal(s->body_moby, s->f3C0 ? 10 : 11, joint);
                    if (D_00223770 == 0) {
                        D_00223760 = vu0_pack(vu0_pair_const(0x3F800000, 0x3E4CCCCD), vu0_pair_const(0xBF333333, 0));
                        D_00223770 = 1;
                    }
                    if (D_00223790 == 0) {
                        D_00223780 = vu0_pack(vu0_pair_const(0x3F800000, 0xBE4CCCCD), vu0_pair_const(0xBF333333, 0));
                        D_00223790 = 1;
                    }
                    aim = s->f3C0 ? &D_00223760 : &D_00223780;
                    rotate(&dir, aim, m->basis);
                    homing_shot_spawn(s->target_moby, &joint[3], &dir, &point, height + 0.5f, 510.0f, (f32)s->f58, 120, s->f3C0);
                    dir = vu0_resize_copy(dir, 0.40000004f);
                    effect_spawn_spark_burst(&D_002225A0, joint[3], dir, 4, 0.5f, 0.20000002f, 0, 0, 0xC0C04020, 0.004f, 0);
                    effect_spawn_spark_burst(&D_002225A0, joint[3], dir, 4, 0.5f, 0.20000002f, 0, 0, 0x80802010, 0.004f, 0);
                }
            }
            if (m->state_frames > 200) {
                if (s->f3C4 != -1) {
                    sound_stop_handle(s->f3C4);
                    s->f3C4 = -1;
                }
                func_00474368(m, 0, -1);
            }
            break;
        }
        break;
    }
    m->state_frames++;
}
