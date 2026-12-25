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
} F4;
typedef struct {
    u8 pad0;
    u8 f1;
    u8 pad2[0xE];
    vu0_q f10;
    vu0_q f20;
    u8 pad30[0x10];
    F4 f40;
    F4 f50;
    F4 f60;
    f32 f70;
    u8 pad74[4];
    Obj1 *f78;
} Layer1;

extern void func_0046C7D0(s32, long);
extern void angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void func_0046C718(Obj1 *, void *, Layer1 *);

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
void joint_layer_update(Obj1 *moby, Layer1 *layer, void *point, f32 gain, f32 damping) {
    if (layer->f78 != 0) {
        if (layer->f78 == moby) goto test;
        if (layer->f1 != 0 && layer->f78->state < 127) {
            func_0046C7D0((s32)layer->f78, (long)layer);
        }
        layer->f1 = 0;
    }
    layer->f78 = moby;
test:
    if (layer->f60.x == 0.0f && layer->f60.y == 0.0f && layer->f60.z == 0.0f && layer->f70 == 1.0f &&
        fabs_asm(layer->f40.x) < 0.005f && fabs_asm(layer->f40.y) < 0.005f && fabs_asm(layer->f40.z) < 0.005f) {
        if (layer->f1 != 0) func_0046C7D0((s32)moby, (long)layer);
    } else {
        s32 bits;
        vu0_q xy, zw;
        angle_spring_step(&layer->f40.x, &layer->f50.x, layer->f60.x, gain, damping, 0.0f, 0);
        angle_spring_step(&layer->f40.y, &layer->f50.y, layer->f60.y, gain, damping, 0.0f, 0);
        angle_spring_step(&layer->f40.z, &layer->f50.z, layer->f60.z, gain, damping, 0.0f, 0);
        if (layer->f1 == 0) func_0046C718(moby, point, layer);
        quat_of(&layer->f10, &layer->f40.x);
        bits = *(s32 *)&layer->f70;
        xy = vu0_pair_mixed(bits, bits);
        zw = vu0_pair_mixed(bits, 0);
        layer->f20 = vu0_set_xyz(layer->f20, vu0_join(xy, zw));
        qzero_r(&layer->f60);
        layer->f70 = 1.0f;
    }
}
