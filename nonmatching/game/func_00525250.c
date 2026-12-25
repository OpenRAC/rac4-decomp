/* Not matching yet: BYTES 16/1020 (6 words differ) (tools/try_func.py func_00525250 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
} Stand;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x150 - 0xB0];
    vu0_q velocity;
    u8 pad160[0x280 - 0x160];
    vu0_q ground;
    u8 pad290[0x2CC - 0x290];
    f32 groundDistance;
    u8 pad2D0[0x2E4 - 0x2D0];
    f32 waterHeight;
    u8 pad2E8[0x350 - 0x2E8];
    vu0_q normal;
    s32 onGround;
    u8 pad364[0x1940 - 0x364];
    vu0_q cameraVelocity;
    vu0_q cameraTarget;
    u8 pad1960[0x10];
    vu0_q cameraMatrix[3];
    u8 pad19A0[0x19D0 - 0x19A0];
    f32 lean;
    u8 pad19D4[0x1A58 - 0x19D4];
    Stand *stand;
    u8 pad1A5C[0x1AE0 - 0x1A5C];
    s32 mode;
    u8 pad1AE4[0x1AFC - 0x1AE4];
    f32 height;
    f32 heightSpeed;
    s32 landed;
    u8 pad1B08[0x25C4 - 0x1B08];
    f32 timeScale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 stateKind;
    u8 pad25D8[0x2ECD - 0x25D8];
    u8 crouched;
} Hero;

extern f32 D_0021DDF4;
extern f32 D_0021DDF8;
extern void func_00524BF0(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00524B88(Hero *, vu0_q *);
extern f32 func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);

/* Whether a normal leans more to the side than it points up. */
static __inline__ s32 is_level(vu0_q normal) {
    f32 side = vec_x(normal) + vec_y(normal);

    s32 flag = 1;
    if (!(__builtin_fabsf(side) < __builtin_fabsf(vec_z(normal)))) flag = 0;
    return flag ^ 1;
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ f32 length_between(const vu0_q *a, const vu0_q *b) {
    return length_of(vu0_sub_xyz(*a, *b));
}

/* Works out the point above the hero that the camera looks at. Its height goes towards one that depends on what the
 * hero is doing. */
void func_00525250(Hero *hero) {
    f32 accel, limit, target;
    vu0_q offset, sum, point;

    if (hero->height == 0.0f) {
        hero->height = 1.15f;
    }
    accel = D_0021DDF8 * 32.0f * hero->timeScale;
    limit = D_0021DDF4 * 64.0f * hero->timeScale;
    if (hero->mode == 1) {
        target = 2.0f;
    } else {
        if (((hero->state == 4 || hero->state == 0x15) && hero->mode == 2) || hero->crouched) {
            target = 0.6f;
        } else {
            target = 1.15f;
        }
        if (hero->stateKind == 3) {
            target = 1.75f;
        }
    }
    hero->cameraVelocity = hero->velocity;
    if (hero->mode == 1) {
    if (hero->stateKind == 4 && hero->state != 0x83 && hero->state != 0x1B) {
        if (hero->groundDistance < 3.5f && hero->landed == 0) {
            if (hero->onGround == 0 || is_level(hero->normal)) {
                func_00524BF0(hero, &hero->cameraVelocity, &hero->velocity, 0.0f);
                hero->height -= func_00524B88(hero, &hero->velocity);
                { vu0_q feet = hero->position; target = length_of(vu0_sub_xyz(hero->ground, feet)); }
                if (1.0f < target) {
                    target = hero->groundDistance;
                }
                target = 2.0f - target;
            }
        } else {
            hero->landed = 1;
        }
    } else {
        hero->landed = 0;
    }
    }
    func_00475AD0(&hero->height, &hero->heightSpeed, target, accel, accel, limit);
    offset = vu0_resize_at_slot(&hero->stand->up, hero->height);
    sum = vu0_copy(offset);
    sum = vu0_add_xyz(sum, hero->position);
    point = sum;
    hero->cameraTarget = point;
    if (hero->stateKind == 0x19 || hero->state == 0x69) {
        point = vu0_max_z(point, vu0_float_x(hero->waterHeight + 0.75f));
        hero->cameraTarget = point;
    }
    if (0.0f < hero->lean) {
        f32 sc[2];
        s32 vf15;
        vu0_q lanes;

        lanes = vu0_call_c60(hero->lean, vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        offset = vu0_join(vu0_z_and_zero(sc[1]), vu0_z_and_zero(sc[0]));
        offset = vu0_scale_xyz(offset, vu0_float_x(hero->lean / 1.5707964f * 0.45f));
        hero->cameraTarget = vu0_add_xyz(hero->cameraTarget, vu0_turn(offset, hero->cameraMatrix));
    }
}
