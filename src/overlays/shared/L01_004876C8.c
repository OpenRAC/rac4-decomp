/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
};

struct Vars {
    u8 pad0[0xF8];
    u8 fF8;
    u8 padF9[0x294 - 0xF9];
    f32 f294;
    f32 f298;
    f32 f29C;
    s32 f2A0;
    u8 pad2A4[0x2B4 - 0x2A4];
    s32 f2B4;
    u8 pad2B8[0x2CC - 0x2B8];
    f32 f2CC;
    u8 f2D0;
    u8 f2D1;
    u8 f2D2;
    u8 pad2D3[0x2F0 - 0x2D3];
    vu0_q f2F0;
    vu0_q f300;
    vu0_q f310;
    vu0_q f320;
    vu0_q f330;
};

typedef struct {
    u8 pad0[0x412];
    s16 f412;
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
    Moby *f18;
    u8 pad1C[4];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
} Hit;

extern Hit trace_result;
extern Hero *hero_pointers[];
extern s32 D_002239D0;
extern s32 D_00222B50[2];
extern s32 draw_callbacks;
s32 D_00221B40 = 6;

extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 math_atan2(f32, f32);
extern f32 func_L01_0064EEA8(f32);
extern f32 math_approach(f32 *, f32, f32);
extern void func_004742B0(void *, void *, s32, vu0_q, f32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_L01_00627B10(s32, vu0_q *, vu0_q *);
extern s32 rand_below(s32);
extern u8 *func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void func_00494210(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void sparking_beam_draw(void *);

/* Reads a bone's matrix and returns its position. */
static __inline__ vu0_q bone(Moby *moby, s32 n, vu0_q *m) {
    moby_joint_world_matrix(moby, n, m);
    return m[3];
}

/* Length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Lets the beam grow and returns it along the direction v. */
static __inline__ vu0_q grow(Vars *vars, vu0_q v) {
    f32 yaw = math_atan2(vec_x(v), vec_y(v));
    f32 pitch = math_atan2(length_xy(v), vec_z(v));

    math_approach(&vars->f2CC, vars->f294, func_L01_0064EEA8(1.1166667f));
    return vector_from_angles(&D_002239D0, vars->f2CC, yaw, pitch);
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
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

    func_004EE000(-1);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(trace_result.f18) && in_state(trace_result.f18, 3)) {
            moby_set_state(trace_result.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Charges a turret's beam: moves its aim after the target, draws sparks that gather at the muzzle, and at full charge fires the
 * beam and spawns the flash and the sparks at the point that it hits. */
void func_L01_004876C8(Moby *moby, f32 charge) {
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

        place = vars->f310;
        speed = vector_limit_length(vu0_sub_xyz(vu0_sub_xyz(vars->f2F0, place), vars->f300), vars->f29C * 0.00027777778f);
        speed = vector_limit_length(vu0_add_xyz(vars->f300, speed), vars->f298 * 0.016666668f);
        vars->f300 = speed;
        place = vu0_add_xyz(vars->f310, speed);
        vars->f310 = place;
    }
    for (i = 0; i < 3; i++) {
        vu0_q offset, point, way;
        s32 life = rand_int(15, 30);
        s32 color = color_mix(0x402040FF, 0x402040FF, rand_range(0.0f, 1.0f));
        f32 size = rand_range(0.7f, 0.9f);
        f32 rate = size / (f32)life;
        f32 yaw = rand_angle();

        offset = vector_from_angles(&D_002239D0, size, yaw, rand_angle());
        point = vu0_add_xyz(end, offset);
        way = vu0_resize_copy(vu0_sub_xyz(end, point), rate);
        particle_type_61_spawn(&point, &way, life, color, 0, 0x40, 0x80, 42000.0f, 63000.004f, 0.0f, D_00221B40);
    }
    if (charge < 1.0f) {
        vars->f2D1 = (s32)(charge * 255.0f);
    } else {
        vars->f2D1 = 0;
        aim = grow(vars, dir);
        {
            {
                Damage damage;
                s32 hit, n;
                Hero *hero;

                flat = aim;
                vu0_unit_xy(&flat);
                flat = vu0_set_z(flat, vu0_const_x(0x3F800000));
                func_004742B0(&damage, moby, 0x11, flat, vars->fF8);
                damage.f19 = 1;
                vars->f320 = vu0_add_xyz(pos, aim);
                hit = trace(&pos, &vars->f320, 0, moby, &damage);
                if (hit) {
                    vu0_q *point = &trace_result.f20;

                    vars->f320 = point[0];
                    vars->f330 = point[2];
                    vars->f2D2 = 1;
                    if (trace_result.f18 != 0) {
                        vars->f2D0 = 0;
                        if (trace_result.f18->fBC == 0x23F7) {
                            vars->f2B4 = vars->f2B4 > 40 ? 40 : vars->f2B4;
                            for (n = 0, hero = hero_pointers[0]; n < 10; hero = hero_pointers[++n]) {
                                if (hero != 0 && hero->moby == trace_result.f18) {
                                    hero->f412 = 20;
                                }
                            }
                        }
                    } else {
                        vars->f2D0 = 1;
                    }
                } else {
                    vars->f2D2 = 0;
                }
            }
        }
        func_L01_00627B10(vars->f2A0, &pos, &vars->f320);
        if (rand_below(4) == 0) {
            func_004932F0(&end, 0x1C, 3.5f, 0.1f, 0xBF204080, 2, 1, *(vu0_q *)D_00222B50, 0.0f, 1);
            func_004932F0(&end, 0x1C, 2.5f, 0.1f, 0xBF2040A0, 2, -1, *(vu0_q *)D_00222B50, 0.0f, 1);
            func_004932F0(&end, 0x1C, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, *(vu0_q *)D_00222B50, 0.0f, 1);
            func_004932F0(&end, 0x1C, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, *(vu0_q *)D_00222B50, 0.0f, 1);
            func_00494210(&end, 0x28, 0.5985f, 0.4655f, 0x46787878, 2, 2, (vu0_q *)D_00222B50, 0, 2, 6, 1);
            func_00494210(&end, 0x28, 1.1305001f, 0.4655f, 0x46787878, 2, -1, (vu0_q *)D_00222B50, 1, 2, 6, 1);
            func_00494210(&end, 0x28, 1.33f, 0.99750006f, 0x2D787878, 2, 1, (vu0_q *)D_00222B50, 1, 2, 6, 1);
        }
        callback_list_append(&draw_callbacks, sparking_beam_draw, moby);
    }
    if (vars->f2D2 != 0 && 1.0f <= charge) {
        for (i = 0; i < 3; i++) {
            s32 life = rand_int(15, 30);
            s32 color = color_mix(0x801020FF, 0x801020FF, rand_range(0.0f, 1.0f));
            f32 size = rand_range(0.25f, 0.7f);
            f32 rate = size / (f32)life;
            f32 yaw = rand_angle();
            vu0_q offset, from, way;

            offset = vector_from_angles(&D_002239D0, size, yaw, rand_angle());
            from = vars->f320;
            way = vu0_resize_copy(offset, rate);
            particle_type_61_spawn(&from, &way, life, color, 0, 0xC0, 0, 21000.0f, 42000.0f, 0.0f, D_00221B40);
        }
    }
}
