/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 state;
    s32 timer;
    f32 minZ;
    f32 gravity;
} Fall;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Fall fall;
} Particle;

extern struct { u8 *p; } D_0021EAC0;
extern vu0_q D_0023EB60[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_00445488(void);
extern f32 func_004746C8(vu0_q, s32);
extern void func_00493040(vu0_q *, f32, u8 *, s32, f32);
extern void func_L00_00613038(vu0_q *, s32, f32, f32);
extern void func_00490AC8(Particle *);

static __inline__ vu0_q addVelocity(vu0_q velocity, vu0_q position) {
    return vu0_add_xyz(position, velocity);
}

static __inline__ s32 isLess(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b)) {
        r = 0;
    }
    return (u8)r;
}

/* Update of a falling particle: it flies freely, ends where its path hits the world, or settles on a surface below it;
 * gravity pulls it down and, once its time is up or it is below its floor, it fades out and is freed. */
void func_L00_0060EC50(Particle *p) {
    Fall *d = &p->fall;
    vu0_q next;
    f32 z;

    if (d->state == 0) {
        p->position = vu0_add_xyz(p->position, d->velocity);
    } else if (d->state == 1) {
        next = addVelocity(d->velocity, p->position);
        if (func_00441088(&p->position, &next, 2, 0, 0) != 0) {
            if (func_00445488() == 0) {
                func_00493040(D_0023EB60, 0.2f, D_0021EAC0.p, -1, 5250.0f);
            }
            func_00490AC8(p);
            return;
        }
        p->position = next;
    } else if (d->state == 3) {
        p->position = addVelocity(d->velocity, p->position);
        z = func_004746C8(p->position, 0);
        if (isLess(vec_z(p->position), z)) {
            p->position = vu0_set_z(p->position, vu0_float_x(z));
            func_00493040(&p->position, 0.2f, D_0021EAC0.p, -1, 5250.0f);
            func_00490AC8(p);
            return;
        }
    } else {
        vu0_q hit;
        hit = addVelocity(d->velocity, p->position);
        if (func_00441088(&p->position, &hit, 2, 0, 0) != 0) {
            if (func_00445488() != 0) {
                D_0023EB60[0] = vu0_add_z(D_0023EB60[0], vu0_const_x(0x3D4CCCCD));
                func_L00_00613038(D_0023EB60, -1, 0.25f, 3150.0f);
            }
            func_00490AC8(p);
            return;
        }
        p->position = hit;
    }
    d->velocity = vu0_sub_z(d->velocity, vu0_load_x(d->gravity));
    p->angle += 2;
    if (--d->timer <= 0 || isLess(vu0_lane_z(p->position), d->minZ)) {
        p->color += 0xF0000000;
        if (p->color < 0) {
            func_00490AC8(p);
        }
    }
}
