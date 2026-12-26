#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x70];
    u8 *x70;
    u8 pad74[0x94 - 0x74];
    s32 x94;
} Obj;

typedef struct {
    u8 pad0[0x70];
    u8 *x70;
    u8 pad74[0xB0 - 0x74];
} Ent;

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    u8 pad18[4];
    f32 x1C;
    f32 x20;
    f32 x24;
} SC;

typedef struct {
    u8 pad0[0x2C];
    f32 distance;
    f32 height;
    u8 pad34[8];
    s16 distance_set;
    s16 height_set;
    f32 distance_target;
    f32 distance_velocity;
    f32 distance_gain;
    f32 height_target;
    f32 height_velocity;
    f32 height_gain;
    f32 rest_distance;
} Springs;

typedef struct {
    u8 pad0[0xD0];
    f32 height;
    f32 height_target;
    f32 height_gain;
    f32 height_velocity;
    u8 padE0[0xF9 - 0xE0];
    u8 xF9;
    s16 height_set;
    u8 padFC[0x104 - 0xFC];
    f32 spring_gain;
    f32 spring_damping;
    s16 spring_frames;
} CameraLookPoint;

typedef struct {
    u8 pad0[2];
    s16 x2;
    u8 pad4[0x1C - 4];
    f32 x1C;
    f32 x20;
    u8 pad24[4];
    f32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    f32 x38;
} SR;

typedef struct {
    u8 pad0[0x3C];
    f32 radius_scale;
    f32 x40;
    f32 radius_step;
    s32 collision_mask;
    u8 pad4C[2];
    s16 x4E;
} CameraSweep;

typedef struct {
    u8 pad0[6];
    s16 blocked;
    u8 pad8[4];
    f32 far_distance;
} CameraApproach;

extern f32 str_pw_v_pw_v_pw_v_full;
extern Ent D_0022E110[];
extern s32 D_002221F8;
f32 D_0022206C = 0;
f32 D_00222070 = 0;
f32 D_00222074 = 0;
s32 D_00222078 = 0;

extern f32 camera_spring_value(f32 *v, f32 cur, f32 target, f32 k, f32 damp, f32 limit);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_follow_set_look_spring(s32, f32, f32);

void camera_follow_update_springs(Obj *p)
{
    SC *c;
    Springs *s0;
    CameraLookPoint *s1;
    Springs *o0;
    CameraLookPoint *o1;
    SR *r;
    CameraSweep *t;
    CameraApproach *u;
    u8 *b;
    u8 *ob;
    f32 tgt;

    c = (SC *)(p->x70 + 0x1E0);
    c->x14 = (&str_pw_v_pw_v_pw_v_full)[p->x94];
    c->x1C = 0.0f;
    c->x20 = 0.0f;
    c->x10 = 0.0f;
    c->x24 = 0.0f;
    b = p->x70;
    s0 = (Springs *)(b + 0x180);
    s1 = (CameraLookPoint *)(b + 0x60);
    ob = ((Ent *)(p->x94 * 0xB0 + (u32)D_0022E110))->x70;
    o0 = (Springs *)(ob + 0x180);
    o1 = (CameraLookPoint *)(ob + 0x60);
    if (s0->distance_set != 0) {
        s0->distance = camera_spring_value(&s0->distance_velocity, s0->distance, s0->distance_target, s0->distance_gain, 0.2f, c->x1C);
    } else {
        s0->distance = camera_spring_value(&s0->distance_velocity, s0->distance, o0->distance, s0->distance_gain, 0.2f, c->x1C);
    }
    if (s0->height_set != 0) {
        s0->height = camera_spring_value(&s0->height_velocity, s0->height, s0->height_target, s0->height_gain, 0.2f, 0.0f);
    } else {
        s0->height = camera_spring_value(&s0->height_velocity, s0->height, o0->height, s0->height_gain, 0.2f, 0.0f);
    }
    if (s1->height_set != 0) {
        s1->height = camera_spring_value(&s1->height_velocity, s1->height, s1->height_target, s1->height_gain, 0.2f, 0.0f);
    } else {
        s1->height = camera_spring_value(&s1->height_velocity, s1->height, o1->height, s1->height_gain, 0.2f, 0.0f);
    }
    s0->distance_set = 0;
    s0->height_set = 0;
    *(s32 *)&s0->distance_target = 0;
    *(s32 *)&s0->height_target = 0;
    s0->rest_distance = o0->distance;
    s1->height_set = 0;
    s1->height_target = 0.0f;
    *(s16 *)(p->x70 + 0x10) = 1;
    r = (SR *)(p->x70 + 0x20);
    r->x1C = 0.005f;
    r->x20 = 0.2f;
    r->x2 = 0;
    if (r->x2C != 0.0f) {
        math_approach_accel(&r->x28, &r->x30, r->x2C, r->x34, r->x38, 1.0f);
    } else if (r->x28 != 0.0f) {
        math_approach_accel(&r->x28, &r->x30, 0.0f, r->x34, r->x38, 1.0f);
    }
    *(s32 *)&r->x2C = 0;
    camera_follow_set_look_spring(p->x94, D_0022206C, D_00222074);
    *(f32 *)((u8 *)s1 + 0x104) = D_00222070;
    *(f32 *)((u8 *)s1 + 0x108) = D_00222074;
    *(u8 *)((u8 *)s1 + 0xF9) = 0;
    *(s16 *)((u8 *)s1 + 0x10C) = (D_00222078 * 5 + 2) / 6;
    t = (CameraSweep *)(p->x70 + 0x210);
    t->radius_step = 0.1f;
    t->radius_scale = 1.0f;
    t->x40 = 8.0f;
    t->collision_mask = (&D_002221F8)[p->x94];
    t->x4E = 0;
    u = (CameraApproach *)(p->x70 + 0x260);
    u->far_distance = 6.0f;
    u->blocked = 0;
}
