/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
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
extern f32 frame_time_scale;
extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 math_approach(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Whether the hero is more than half a radius away from the earlier position, on the ground plane. */
static __inline__ s32 farFrom(Hero *p) {
    vu0_q saved[2];
    vu0_q v, sum, root;
    s32 r;
    { vu0_q o = p->position; v = vu0_sub_xyz(p->field1E0, o); }

    sum = vu0_sum_xy(vu0_square(v));
    root = vu0_sqrt(sum, saved);
    r = p->radius * 0.5f < vu0_read_x(root);
    return (u8)r;
}

/* Eases the hero's collision capsule toward the size for its state. */
void hero_update_coll_capsule(Hero *hero, s32 snap) {
    Capsule *capsule = hero->capsule;
    s32 type = hero->type;
    hero->topTarget = capsule->top;
    hero->bottomTarget = capsule->bottom;
    hero->radiusTarget = capsule->radius;
    if (type == 4) {
        if (hero->field1D1C < hero->stateTimer && !hero->field1D0E)
            hero->bottomTarget = hero->field1D28;
    } else if (hero->action == 6) {
        hero->bottomTarget = capsule->field1C;
    } else if (hero->action == 4 || hero->field2ECD) {
        hero->topTarget = 0.8f - capsule->radius;
    } else if ((u32)(type - 0x11) < 2) {
        hero->topTarget = capsule->top - 0.8f;
        hero->bottomTarget = capsule->bottom - 0.7f;
    } else if (hero->action == 0x7E) {
        hero->radiusTarget = 0.8f;
    }
    if (snap) {
        f32 r = hero->radiusTarget;
        hero->top = hero->topTarget;
        hero->bottom = hero->bottomTarget;
        hero->radiusSq = r * r;
        hero->radius = r;
    }
    if (!hero->wallHit || hero->prevType == 0x12 || hero->field25E8 == 0x12 ||
        hero->bottom < hero->capsule->bottom - 0.17f || hero->type == 0x11 || hero->field434 || farFrom(hero)) {
        math_approach(&hero->top, hero->topTarget, frame_time_scale * 0.02f * hero->timeStep);
        math_approach(&hero->bottom, hero->bottomTarget, frame_time_scale * 0.02f * hero->timeStep);
        game_spring(&hero->radius, &hero->radiusVelocity, hero->radiusTarget, hero_motion_rate_scale * 0.02f * hero->timeStep,
                      hero_motion_rate_scale * 0.3f * hero->timeStep, seconds_per_frame * 4.0f * hero->timeStep);
        hero->radiusSq = hero->radius * hero->radius;
    }
}
