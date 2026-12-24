/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    f32 radius;
    f32 top;
    f32 bottom;
    f32 field1C;
} Capsule;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x1E0 - 0xB0];
    vu0_q field1E0;
    f32 top;
    f32 bottom;
    f32 topTarget;
    f32 bottomTarget;
    f32 radiusTarget;
    f32 radius;
    f32 radiusVelocity;
    u8 pad20C[0x226 - 0x20C];
    u8 wallHit;
    u8 pad227[0x240 - 0x227];
    f32 radiusSq;
    u8 pad244[0x370 - 0x244];
    s32 stateTimer;
    u8 pad374[0x434 - 0x374];
    u8 field434;
    u8 pad435[0x1D0E - 0x435];
    u8 field1D0E;
    u8 pad1D0F[0x1D1C - 0x1D0F];
    s16 field1D1C;
    u8 pad1D1E[0x1D28 - 0x1D1E];
    f32 field1D28;
    u8 pad1D2C[0x25C4 - 0x1D2C];
    f32 timeStep;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 action;
    s32 step;
    s32 type;
    s32 field25D8;
    s32 prevType;
    s32 field25E0;
    s32 field25E4;
    s32 field25E8;
    u8 pad25EC[0x2ECD - 0x25EC];
    u8 field2ECD;
    u8 pad2ECE[0x2EEC - 0x2ECE];
    Capsule *capsule;
} Hero;
extern f32 D_0021DDE8;
extern f32 D_0021DDEC;
extern f32 D_0021DDF4;
extern f32 func_004757A0(f32 *, f32, f32);
extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);

/* Whether the hero is more than half a radius away from the earlier position, on the ground plane. */
static __inline__ s32 farFrom(Hero *p) {
    vu0_q saved[2];
    vu0_q v, sum, root;
    f32 limit;
    s32 r;
    { vu0_q o = p->position; v = vu0_sub_xyz(p->field1E0, o); }

    sum = vu0_sum_xy(vu0_square(v));
    root = vu0_sqrt(sum, saved);
    r = p->radius * 0.5f < vu0_read_x(root);
    return (u8)r;
}

/* Eases the hero's collision capsule toward the size for its state. */
void func_L00_006BECA0(Hero *p, s32 snap) {
    Capsule *c = p->capsule;
    s32 type = p->type;
    p->topTarget = c->top;
    p->bottomTarget = c->bottom;
    p->radiusTarget = c->radius;
    if (type == 4) {
        if (p->field1D1C < p->stateTimer && !p->field1D0E)
            p->bottomTarget = p->field1D28;
    } else if (p->action == 6) {
        p->bottomTarget = c->field1C;
    } else if (p->action == 4 || p->field2ECD) {
        p->topTarget = 0.8f - c->radius;
    } else if ((u32)(type - 0x11) < 2) {
        p->topTarget = c->top - 0.8f;
        p->bottomTarget = c->bottom - 0.7f;
    } else if (p->action == 0x7E) {
        p->radiusTarget = 0.8f;
    }
    if (snap) {
        f32 r = p->radiusTarget;
        p->top = p->topTarget;
        p->bottom = p->bottomTarget;
        p->radiusSq = r * r;
        p->radius = r;
    }
    if (!p->wallHit || p->prevType == 0x12 || p->field25E8 == 0x12 ||
        p->bottom < p->capsule->bottom - 0.17f || p->type == 0x11 || p->field434 || farFrom(p)) {
        func_004757A0(&p->top, p->topTarget, D_0021DDE8 * 0.02f * p->timeStep);
        func_004757A0(&p->bottom, p->bottomTarget, D_0021DDE8 * 0.02f * p->timeStep);
        func_004758E8(&p->radius, &p->radiusVelocity, p->radiusTarget, D_0021DDEC * 0.02f * p->timeStep,
                      D_0021DDEC * 0.3f * p->timeStep, D_0021DDF4 * 4.0f * p->timeStep);
        p->radiusSq = p->radius * p->radius;
    }
}
