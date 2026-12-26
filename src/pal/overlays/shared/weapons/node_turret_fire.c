/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x310];
    Moby *target;
    u8 pad314[4];
    s32 timer[1];
    s32 f31C;
    s32 f320;
    s32 f324;
    s32 f328;
    f32 shot_speed;
    f32 f330;
    s32 f334;
    s32 f338;
    u8 pad33C[4];
    f32 f340;
    u8 pad344[8];
    f32 f34C;
} NodeTurretVars;
struct Moby {
    u8 pad0[0x24];
    Class *class_data;
    u8 pad28[0x70];
    s32 collision;
    u8 pad9C[0x10];
    NodeTurretVars *vars;
    u8 padB0[0xC];
    s16 class_id;
};
typedef struct {
    u32 kind;
    u8 pad4[0x1C];
    vu0_q velocity;
    u8 pad30[0x70];
    vu0_q position;
    u8 padB0[0x251C];
    s32 f25CC;
} Guber;
typedef struct {
    s32 joint[2];
} Barrels;
typedef struct {
    vu0_q q;
} Vec;

extern const Barrels node_turret_muzzle_joints[];
extern Moby *coll_hit_moby[];
extern vu0_q collision_hit_point;
extern s32 guber_uid_type_mask;
extern s32 guber_uid_type_shift;
s32 D_L01_00222148 = 0x60805020;
s32 D_L01_0022214C = 0x60FF1010;
s32 D_L01_00222150 = 0x30101030;
s32 D_L01_00222154 = 0x00201810;
s32 D_L01_00222158 = 0x007F1010;
s32 D_L01_0022215C = 0x00101030;
extern s32 timer_tick_pal(void *);
extern void func_00474368(void *, s32, s32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, s32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Guber *moby_get_guber(Moby *);
extern s32 turret_target_is_vehicle(Moby *);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, f32, s32);
extern void node_turret_bolt_spawn(Moby *, vu0_q, vu0_q, s32, s32, f32, f32, f32);

static __inline__ void sub_to(vu0_q *v, const vu0_q *w) {
    *v = vu0_sub_xyz(*v, *w);
}
static __inline__ void add_to(vu0_q *v, const vu0_q *w) {
    *v = vu0_add_xyz(*v, *w);
}
static __inline__ vu0_q sub(vu0_q a, vu0_q b) {
    sub_to(&a, &b);
    return a;
}
static __inline__ vu0_q add(vu0_q a, vu0_q b) {
    add_to(&a, &b);
    return a;
}
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = sub(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_slot_xyz(a, vu0_ones(), saved), saved));
}

static __inline__ Guber *player_of(Moby *moby) {
    Guber *guber = moby_get_guber(moby);
    Guber *player = 0;

    if (guber != 0) {
        player = ((guber->kind & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? guber : 0;
    }
    return player;
}

static __inline__ vu0_q resize_apart(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    product = vu0_mul(v, v);
    weight = vu0_ones();
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word));
    r = v;
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/* Fires the barrels of a gun at its target when its timer runs out. */
void node_turret_fire(Moby *moby) {
    NodeTurretVars *vars = moby->vars;
    s32 count = 1;
    s32 n;

    if (moby->class_id == 0x2556) {
        count = 2;
    }
    if (timer_tick_pal(vars->timer) && vars->target != 0) {
        Barrels barrels = node_turret_muzzle_joints[0];
        s32 *joint = barrels.joint;

        for (n = 0; n < count; n++) {
            vu0_q m[4];
            Vec muzzle, back, front, way;
            vu0_q dir;

            func_00474368(moby, 5, -1);
            moby_joint_world_matrix_pal(moby, joint[n], m);
            muzzle.q = m[3];
            dir = m[1];
            if (moby->class_id == 0x2556) {
                dir = vu0_scale_xyz(m[0], vu0_const_x(0xBF800000));
            }
            back.q = resize_apart(dir, -2.0f);
            back.q = add(back.q, muzzle.q);
            front.q = vu0_resize_at(&dir, -120.0f);
            front.q = add(front.q, muzzle.q);
            moby->collision = 0;
            if (coll_test_sphere(&muzzle.q, 1, 0, 0, 1.5f) && coll_hit_moby[0] != 0 && coll_hit_moby[0] == vars->target) {
                way.q = sub(vu0_scale_xyz(*(vu0_q *)coll_hit_moby[0], vu0_const_x(0x3A800000)), muzzle.q);
            } else if (coll_test_line(&back.q, &front.q, 0, 0, 0)) {
                Guber *guber;

                way.q = sub(collision_hit_point, muzzle.q);
                guber = player_of(vars->target);
                if (guber != 0 && guber->f25CC == 0x37) {
                    f32 time = distance(back.q, guber->position) / (vars->shot_speed * 0.020000001f) * 0.060000002f;

                    way.q = sub(add(collision_hit_point, vu0_scale_xyz(guber->velocity, vu0_float_x(time))), muzzle.q);
                }
            } else {
                vu0_q from = muzzle.q;

                way.q = sub(front.q, from);
            }
            way.q = vu0_resize_at(&way.q, vars->shot_speed * 0.020000001f);
            moby->collision = moby->class_data->collision;
            if (vars->f320 != 0) {
                s32 life = vars->f338;
                s32 limit;

                if (turret_target_is_vehicle(vars->target)) {
                    limit = (s32)(vars->f34C / vars->shot_speed * 50.0f) + 17;
                } else {
                    limit = (s32)(vars->f340 / vars->shot_speed * 50.0f) + 8;
                }
                shot_1b1e_spawn(moby, &muzzle.q, &way.q, vars->f324, 0x80FFFFFF, 3.0f, (f32)vars->f334 * 0.017453292f * 0.020000001f,
                                  vars->target, life < limit ? limit : life, vars->f330, vars->f31C);
            } else {
                s32 inner = D_L01_00222148;
                s32 outer = D_L01_00222154;

                if (vars->f31C == 0) {
                    inner = D_L01_0022214C;
                    outer = D_L01_00222158;
                } else if (vars->f31C == 1) {
                    inner = D_L01_00222150;
                    outer = D_L01_0022215C;
                }
                node_turret_bolt_spawn(moby, muzzle.q, way.q, inner, outer, (f32)vars->f324, 1.0f, 25.0f);
            }
        }
        vars->timer[0] = frames_50(vars->f328);
    }
}
