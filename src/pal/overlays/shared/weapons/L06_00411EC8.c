/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 f14;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[8];
    u8 damage;
    u8 pad2A[2];
    u8 slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_002424C0[];
extern vu0_q D_00239880[];
extern s32 D_002224D0;
extern f32 D_0022250C;
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_0043FFF0(vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_0046C6B0(void *);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(void *, s32, s32);
extern Moby *moby_damage_get(Moby *, s32, s32);
extern void func_004780F0(Moby *, vu0_q, s32, f32, f32);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void func_L00_005F11F8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_L01_0042FA70(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern vu0_q func_L01_005A32E0(void *, vu0_q, f32, f32, f32);
extern vu0_q func_L01_005A3798(void *, s32);

static __inline__ s32 is_outside(vu0_q v) {
    s32 outside = 0;

    if (vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f ||
        vec_z(v) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

static __inline__ Moby *hitter_of(Moby *moby) {
    if (moby->slot == 0xFF || (&D_002424C0[0] + moby->slot)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0x0FFFFFFF, 0);
}

static __inline__ void set(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
}

static __inline__ void fall(vu0_q *v, f32 by) {
    *v = vu0_sub_z(*v, vu0_lit_x(by));
}

/* A shot that flies on under gravity until it hits something or leaves the level, and that a hit turns around. point is
 * read before it is set, as on the disc: lq $a1, 0xD0($sp) in front of func_L01_005A32E0. */
void func_L06_00411EC8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q point;

    switch (moby->state) {
    case 0:
        vars->velocity = *(vu0_q *)&D_002224D0;
        vars->f10 = 0.0f;
        vars->f14 = 0.0f;
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        Moby *hitter;

        func_L00_005F11F8(moby, &vars->f10, &vars->f14, 0.35f, 0.030000001f, -1.0f);
        hitter = hitter_of(moby);
        if (hitter != 0) {
            f32 speed;
            f32 spread;

            vars->velocity = hitter->position;
            speed = (f32)hitter->damage * 8.0f;
            spread = speed * 0.25f;
            speed = func_00472EB8(speed - spread, speed + spread);
            vars->velocity = vu0_resize_copy(hitter->position, speed * 0.020000001f);
            vars->velocity = vector_limit_length(vars->velocity, 0.44000003f);
            point = func_L01_005A32E0(moby, point, moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
            func_004780F0(moby, point, -1, moby->scale * 12.0f, 13.0f);
            func_004E2EF0(0, 0, moby);
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2: {
        vu0_q probe;
        vu0_q next;
        vu0_q *position;

        if (is_outside(moby->position)) {
            func_0046C6B0(moby);
            break;
        }
        {
            s32 first;
            s32 second;

            fall(&vars->velocity, 0.006f);
            position = &moby->position;
            next = moby->position;
            next = vu0_add_xyz(next, vars->velocity);
            probe = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->velocity, vu0_lit_x(4.0f)));
            if (D_0022250C < 0.9f) {
                vu0_q back;

                set(&back, -vec_x(vars->velocity), -vec_y(vars->velocity), -vec_z(vars->velocity));
                back = vu0_scale_xyz(back, vu0_lit_x(0.35f));
                 point = func_L01_005A32E0(moby, point, moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
                {
                    /* FAKEMATCH: sparks along the way back. A nested function, only so that point lives on the stack; the result of func_L01_005A32E0 goes straight into it. */
                    __inline__ void trail(vu0_q way, f32 size) {
                        func_L01_0042FA70(point, way, -100000.0f, size, -5.0f, 0x1E, 7, 5, 2, 0x40, 0);
                    }

                    trail(back, moby->scale * 25.0f);
                }
            }
            if (coll_test_line(position, &probe, 0x82, 0, 0) != 0) {
                vu0_q normal;
                vu0_q direction;
                vu0_q up;

                func_0046CAB8(moby, &first, &second);
                normal = D_00239880[0];
                vu0_normalize(&normal);
                direction = vars->velocity;
                up = func_L01_005A3798(moby, 1);
                func_0043FFF0(&direction, &normal, &up, 0.4f, 0.2f);
                func_0047BFE0(moby, first, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                explosion_spawn(moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)func_00472EB8(2.0f, 4.0f),
                              moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, direction);
                func_004E2EF0(1, 0, moby);
                func_0046C6B0(moby);
            } else {
                moby->position = next;
            }
        }
        break;
    }
    }
}
