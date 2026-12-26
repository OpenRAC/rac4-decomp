/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct DroneBeamVars DroneBeamVars;

typedef struct {
    u8 pad0[0x18];
    u8 **f18;
} Anim;

typedef struct {
    u8 pad0[0x48];
    Anim *anims[1];
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_data;
    u8 pad28[0x54 - 0x28];
    u8 anim_id;
    u8 pad55[0xAC - 0x55];
    DroneBeamVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
};

struct DroneBeamVars {
    u8 pad0[0x289];
    u8 beam_damage;
    u8 pad28A[0x310 - 0x28A];
    vu0_q aim_point;
    u8 pad320[0x5A0 - 0x320];
    vu0_q beam_end;
    vu0_q f5B0;
    vu0_q beam_target;
    vu0_q beam_target_velocity;
    u8 pad5E0[0x5EC - 0x5E0];
    f32 beam_length;
    u8 pad5F0[0x613 - 0x5F0];
    u8 f613;
    u8 charge_level;
    u8 beam_hit;
};

typedef struct { vu0_q q; } Vector;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 pad1A[0x16];
} BeamDamageRecord;

typedef struct {
    u8 pad0[0x18];
    Moby *hit_moby;
    u8 pad1C[4];
    vu0_q hit_point;
    u8 pad30[0x10];
    vu0_q f40;
} BeamTraceResult;

extern BeamTraceResult D_L01_00242440;
extern s32 D_00223220;
extern s32 D_L00_00222390[2];
extern s32 draw_callbacks;
extern s32 game_difficulty;

extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 difficulty_scale_value(f32);
extern f32 func_00476080(f32 *, f32, f32);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(void *, s32, s32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_draw_pulsing_beam(void *);

/* Reads a bone's matrix and its position. */
static __inline__ void bone(Moby *moby, s32 n, vu0_q *m, vu0_q *at) {
    moby_joint_world_matrix_pal(moby, n, m);
    *at = m[3];
}

/* Length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Square of the distance between a and b in the ground plane. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q d = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xy(vu0_mul(d, d));
    return vu0_read_x(sum[0]);
}

/* Lets the beam grow and returns it towards a point at the offset to, at most 30 degrees off the direction v. */
static __inline__ vu0_q grow(DroneBeamVars *vars, vu0_q v, vu0_q to) {
    f32 yaw = math_atan2_pal(vu0_lane_x(to), vu0_lane_y(to));
    f32 front = math_atan2_pal(vec_x(v), vec_y(v));
    f32 pitch;
    f32 turn = angle_sub_pal(yaw, front);

    turn = turn > 0.5235988f ? 0.5235988f : turn;
    turn = turn < -0.5235988f ? -0.5235988f : turn;
    yaw = angle_add_pal(front, turn);
    pitch = math_atan2_pal(length_xy(to), vu0_lane_z(to));
    func_00476080(&vars->beam_length, 64.0f, 2.0000002f);
    return vector_from_angles_pal(&D_00223220, vars->beam_length, yaw, pitch);
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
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
        if (is_pod(D_L01_00242440.hit_moby) && in_state(D_L01_00242440.hit_moby, 3)) {
            func_00474368(D_L01_00242440.hit_moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Charges a turret's beam: moves its aim after the target, draws sparks that gather at the muzzle, and at full charge fires the
 * beam and spawns the flash and the sparks at the point that it hits. */
void hover_drone_beam_update(Moby *moby, f32 charge) {
    vu0_q frame[4];
    DroneBeamVars *vars = moby->vars;
    vu0_q dir, delta, aim, flat;
    Vector pos;
    Anim *anim;
    s32 i;

    anim = moby->class_data->anims[moby->anim_id];
    if (anim != 0 && anim->f18 != 0 && anim->f18[0] != 0 && *anim->f18[0] == 5) {
        return;
    }
    bone(moby, 0, frame, &pos.q);
    dir = vu0_neg_xyz(frame[0]);
    delta = vars->beam_target;
    delta = vu0_sub_xyz(delta, pos.q);
    if (1.0f <= charge) {
        s32 saved = game_difficulty;
        vu0_q place, gap, speed;

        if (distance2_xy(moby->position, vars->aim_point) < 49.0f) {
            game_difficulty = 4;
        }
        place = vars->beam_target;
        gap = vu0_sub_xyz(vu0_sub_xyz(vars->aim_point, place), vars->beam_target_velocity);
        gap = vector_limit_length(gap, difficulty_scale_value(12.0f) * 0.00040000002f);
        speed = vars->beam_target_velocity;
        speed = vu0_add_xyz(speed, gap);
        speed = vector_limit_length(speed, difficulty_scale_value(0.16000001f));
        vars->beam_target_velocity = speed;
        place = vu0_add_xyz(vars->beam_target, speed);
        vars->beam_target = place;
        game_difficulty = saved;
    }
    for (i = 0; i < 3; i++) {
        vu0_q offset, point, way;
        s32 life = (rand_int_pal(15, 30) * 5 + 2) / 6;
        s32 color = color_mix_pal(0x80408040, 0x80408040, rand_range_pal(0.0f, 1.0f));
        f32 size = rand_range_pal(0.4f, 0.7f);
        f32 rate = size / (f32)life;
        f32 yaw = rand_angle_pal();

        offset = vector_from_angles_pal(&D_00223220, size, yaw, rand_angle_pal());
        point = vu0_add_xyz(pos.q, offset);
        way = vu0_resize_copy(vu0_sub_xyz(pos.q, point), rate);
        func_L00_0061AB40(&point, &way, life, color, 0, 0x40, 0x80, 42000.0f, 63000.004f, 0.0f, 6);
    }
    if (charge < 1.0f) {
        vars->charge_level = (s32)(charge * 255.0f);
    } else {
        vars->charge_level = 0;
        aim = grow(vars, dir, delta);
        {
            {
                BeamDamageRecord damage;
                s32 hit;

                flat = aim;
                vu0_unit_xy(&flat);
                flat = vu0_set_z(flat, vu0_const_x(0x3F800000));
                damage_record_init_pal(&damage, moby, 0x811, flat, vars->beam_damage);
                vars->beam_end = vu0_add_xyz(pos.q, aim);
                hit = trace(&pos.q, &vars->beam_end, 0, moby, &damage);
                if (hit) {
                    vu0_q *point = &D_L01_00242440.hit_point;

                    vars->beam_end = point[0];
                    vars->f5B0 = point[2];
                    vars->beam_hit = 1;
                    if (D_L01_00242440.hit_moby != 0) {
                        vars->f613 = 0;
                    } else {
                        vars->f613 = 1;
                    }
                } else {
                    vars->beam_hit = 0;
                }
            }
        }
        if (rand_below_pal(4) == 0) {
            particle_spawn_flat_ring(&pos.q, 0x1C, 3.5f, 0.1f, 0xBF408040, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&pos.q, 0x1C, 2.5f, 0.1f, 0xBF20A040, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&pos.q, 0x1C, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&pos.q, 0x1C, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_shrinking_spark(&pos.q, 0x21, 0.5985f, 0.4655f, 0x46787878, 2, 2, (vu0_q *)D_L00_00222390, 0, 2, 6, 1);
            particle_spawn_shrinking_spark(&pos.q, 0x21, 1.1305001f, 0.4655f, 0x46787878, 2, -1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
            particle_spawn_shrinking_spark(&pos.q, 0x21, 1.33f, 0.99750006f, 0x2D787878, 2, 1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
        }
        callback_list_append_pal(&draw_callbacks, moby_draw_pulsing_beam, moby);
    }
    if (vars->beam_hit != 0) {
        s32 n;

        for (n = 0; n < 3; n++) {
            vu0_q offset, from, way;
            s32 life = (rand_int_pal(15, 30) * 5 + 2) / 6;
            s32 color = color_mix_pal(0x80408040, 0x80408040, rand_range_pal(0.0f, 1.0f));
            f32 size = rand_range_pal(0.25f, 0.7f);
            f32 rate = size / (f32)life;
            f32 yaw = rand_angle_pal();

            offset = vector_from_angles_pal(&D_00223220, size, yaw, rand_angle_pal());
            from = vars->beam_end;
            way = vu0_resize_copy(offset, rate);
            func_L00_0061AB40(&from, &way, life, color, 0, 0xC0, 0, 21000.0f, 42000.0f, 0.0f, 6);
        }
    }
}
