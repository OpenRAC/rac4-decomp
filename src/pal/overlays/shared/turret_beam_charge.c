/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
};

struct Vars {
    u8 pad0[0xF8];
    u8 beam_damage;
    u8 padF9[0x294 - 0xF9];
    f32 f294;
    f32 max_aim_speed;
    f32 max_aim_acceleration;
    s32 sound_handle;
    u8 pad2A4[0x2B4 - 0x2A4];
    s32 fire_timer_frames;
    u8 pad2B8[0x2CC - 0x2B8];
    f32 beam_length;
    u8 f2D0;
    u8 charge_alpha;
    u8 beam_hit;
    u8 pad2D3[0x2F0 - 0x2D3];
    vu0_q aim_goal;
    vu0_q aim_velocity;
    vu0_q aim_position;
    vu0_q beam_end;
    vu0_q f330;
};

typedef struct {
    u8 pad0[0x412];
    s16 burn_timer;
    u8 pad414[0x2EF0 - 0x414];
    Moby *moby;
} Hero;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 pad1A[0x16];
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q position;
    u8 pad30[0x10];
    vu0_q f40;
} Hit;

extern Hit D_L01_00242440;
extern Hero *hero_pointers_pal[];
extern s32 D_00223220;
extern s32 D_L00_00222390[2];
extern s32 draw_callbacks;
s32 D_L01_00221BF0 = 6;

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
extern s32 line_sound_set_ends(s32, vu0_q *, vu0_q *);
extern s32 rand_below_pal(s32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void sparking_beam_draw(void *);

/* Reads a bone's matrix and returns its position. */
static __inline__ vu0_q bone(Moby *moby, s32 n, vu0_q *m) {
    moby_joint_world_matrix_pal(moby, n, m);
    return m[3];
}

/* Length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Lets the beam grow and returns it along the direction v. */
static __inline__ vu0_q grow(Vars *vars, vu0_q v) {
    f32 yaw = math_atan2_pal(vec_x(v), vec_y(v));
    f32 pitch = math_atan2_pal(length_xy(v), vec_z(v));

    func_00476080(&vars->beam_length, vars->f294, difficulty_scale_value(1.3400001f));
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
        if (is_pod(D_L01_00242440.moby) && in_state(D_L01_00242440.moby, 3)) {
            func_00474368(D_L01_00242440.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Charges a turret's beam: moves its aim after the target, draws sparks that gather at the muzzle, and at full charge fires the
 * beam and spawns the flash and the sparks at the point that it hits. */
void turret_beam_charge(Moby *moby, f32 charge) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, pos, end, step, aim, flat;
    s32 i;

    if (moby->state == 4) {
        return;
    }
    pos = bone(moby, 3, frame);
    dir = vu0_neg_xyz(frame[1]);
    step = vu0_resize_at(&dir, 0.4f);
    end = vu0_add_xyz(pos, step);
    if (1.0f <= charge) {
        vu0_q place, speed;

        place = vars->aim_position;
        speed = vector_limit_length(vu0_sub_xyz(vu0_sub_xyz(vars->aim_goal, place), vars->aim_velocity), vars->max_aim_acceleration * 0.00040000002f);
        speed = vector_limit_length(vu0_add_xyz(vars->aim_velocity, speed), vars->max_aim_speed * 0.020000001f);
        vars->aim_velocity = speed;
        place = vu0_add_xyz(vars->aim_position, speed);
        vars->aim_position = place;
    }
    for (i = 0; i < 3; i++) {
        vu0_q offset, point, way;
        s32 life = (rand_int_pal(15, 30) * 5 + 2) / 6;
        s32 color = color_mix_pal(0x402040FF, 0x402040FF, rand_range_pal(0.0f, 1.0f));
        f32 size = rand_range_pal(0.7f, 0.9f);
        f32 rate = size / (f32)life;
        f32 yaw = rand_angle_pal();

        offset = vector_from_angles_pal(&D_00223220, size, yaw, rand_angle_pal());
        point = vu0_add_xyz(end, offset);
        way = vu0_resize_copy(vu0_sub_xyz(end, point), rate);
        func_L00_0061AB40(&point, &way, life, color, 0, 0x40, 0x80, 42000.0f, 63000.004f, 0.0f, D_L01_00221BF0);
    }
    if (charge < 1.0f) {
        vars->charge_alpha = (s32)(charge * 255.0f);
    } else {
        vars->charge_alpha = 0;
        aim = grow(vars, dir);
        {
            {
                Damage damage;
                s32 hit, n;
                Hero *hero;

                flat = aim;
                vu0_unit_xy(&flat);
                flat = vu0_set_z(flat, vu0_const_x(0x3F800000));
                damage_record_init_pal(&damage, moby, 0x11, flat, vars->beam_damage);
                damage.f19 = 1;
                vars->beam_end = vu0_add_xyz(pos, aim);
                hit = trace(&pos, &vars->beam_end, 0, moby, &damage);
                if (hit) {
                    vu0_q *point = &D_L01_00242440.position;

                    vars->beam_end = point[0];
                    vars->f330 = point[2];
                    vars->beam_hit = 1;
                    if (D_L01_00242440.moby != 0) {
                        vars->f2D0 = 0;
                        if (D_L01_00242440.moby->class_id == 0x23F7) {
                            vars->fire_timer_frames = vars->fire_timer_frames > 33 ? 33 : vars->fire_timer_frames;
                            for (n = 0, hero = hero_pointers_pal[0]; n < 10; hero = hero_pointers_pal[++n]) {
                                if (hero != 0 && hero->moby == D_L01_00242440.moby) {
                                    hero->burn_timer = 17;
                                }
                            }
                        }
                    } else {
                        vars->f2D0 = 1;
                    }
                } else {
                    vars->beam_hit = 0;
                }
            }
        }
        line_sound_set_ends(vars->sound_handle, &pos, &vars->beam_end);
        if (rand_below_pal(4) == 0) {
            particle_spawn_flat_ring(&end, 0x1C, 3.5f, 0.1f, 0xBF204080, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&end, 0x1C, 2.5f, 0.1f, 0xBF2040A0, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&end, 0x1C, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(&end, 0x1C, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_shrinking_spark(&end, 0x21, 0.5985f, 0.4655f, 0x46787878, 2, 2, (vu0_q *)D_L00_00222390, 0, 2, 6, 1);
            particle_spawn_shrinking_spark(&end, 0x21, 1.1305001f, 0.4655f, 0x46787878, 2, -1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
            particle_spawn_shrinking_spark(&end, 0x21, 1.33f, 0.99750006f, 0x2D787878, 2, 1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
        }
        callback_list_append_pal(&draw_callbacks, sparking_beam_draw, moby);
    }
    if (vars->beam_hit != 0 && 1.0f <= charge) {
        for (i = 0; i < 3; i++) {
            s32 life = (rand_int_pal(15, 30) * 5 + 2) / 6;
            s32 color = color_mix_pal(0x801020FF, 0x801020FF, rand_range_pal(0.0f, 1.0f));
            f32 size = rand_range_pal(0.25f, 0.7f);
            f32 rate = size / (f32)life;
            f32 yaw = rand_angle_pal();
            vu0_q offset, from, way;

            offset = vector_from_angles_pal(&D_00223220, size, yaw, rand_angle_pal());
            from = vars->beam_end;
            way = vu0_resize_copy(offset, rate);
            func_L00_0061AB40(&from, &way, life, color, 0, 0xC0, 0, 21000.0f, 42000.0f, 0.0f, D_L01_00221BF0);
        }
    }
}
