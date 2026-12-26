/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Obj1;
typedef struct {
    f32 x, y, z, w;
} Vector4f;
typedef struct {
    u8 pad0;
    u8 is_attached;
    u8 pad2[0xE];
    vu0_q rotation_quat;
    vu0_q scale;
    u8 pad30[0x10];
    Vector4f angles;
    Vector4f angle_velocities;
    Vector4f target_angles;
    f32 target_scale;
    u8 pad74[4];
    Obj1 *moby;
} JointLayer;

extern void moby_remove_joint_modifier(s32, long);
extern void angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void moby_add_joint_modifier(Obj1 *, void *, JointLayer *);

static __inline__ void quat_of(vu0_q *out, f32 *rot) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 a, b, c, d, x, y, z, w;
    f32 hx = rot[0] * 0.5f, hy = rot[1] * 0.5f, hz = rot[2] * 0.5f;

    vu0_sin_cos(hx, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(hy, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(hz, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    d = sx * cz;
    b = cx * cz;
    c = cx * sz;
    a = sx * sz;
    x = cy * d - sy * c;
    y = cy * a + sy * b;
    z = cy * c - sy * d;
    w = -(cy * b + sy * a);
    *out = vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Drives a joint layer for one frame: springs its rotation to the target angles and applies the target scale. */
void joint_layer_update(Obj1 *moby, JointLayer *layer, void *point, f32 gain, f32 damping) {
    if (layer->moby != 0) {
        if (layer->moby == moby) goto test;
        if (layer->is_attached != 0 && layer->moby->state < 127) {
            moby_remove_joint_modifier((s32)layer->moby, (long)layer);
        }
        layer->is_attached = 0;
    }
    layer->moby = moby;
test:
    if (layer->target_angles.x == 0.0f && layer->target_angles.y == 0.0f && layer->target_angles.z == 0.0f && layer->target_scale == 1.0f &&
        fabs_asm(layer->angles.x) < 0.005f && fabs_asm(layer->angles.y) < 0.005f && fabs_asm(layer->angles.z) < 0.005f) {
        if (layer->is_attached != 0) moby_remove_joint_modifier((s32)moby, (long)layer);
    } else {
        s32 bits;
        vu0_q xy, zw;
        angle_spring_step(&layer->angles.x, &layer->angle_velocities.x, layer->target_angles.x, gain, damping, 0.0f, 0);
        angle_spring_step(&layer->angles.y, &layer->angle_velocities.y, layer->target_angles.y, gain, damping, 0.0f, 0);
        angle_spring_step(&layer->angles.z, &layer->angle_velocities.z, layer->target_angles.z, gain, damping, 0.0f, 0);
        if (layer->is_attached == 0) moby_add_joint_modifier(moby, point, layer);
        quat_of(&layer->rotation_quat, &layer->angles.x);
        bits = *(s32 *)&layer->target_scale;
        xy = vu0_pair_mixed(bits, bits);
        zw = vu0_pair_mixed(bits, 0);
        layer->scale = vu0_set_xyz(layer->scale, vu0_join(xy, zw));
        qzero_r(&layer->target_angles);
        layer->target_scale = 1.0f;
    }
}
