/* cflags: -mvu0-use-vf0-vf2 */
/* C adapted from OpenRAC/rac3-decomp func_L01_00429840. */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x50];
    u32 color;
} Part;

typedef struct {
    u8 pad0[0x23];
    u8 alpha;
    u8 *cls;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0xA8 - 0x74];
    void (*update)(void);
    Part *part;
} Moby;

extern void func_004726D8(void *, f32, f32);
extern f32 func_00472690(void);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern void func_004700B0(Moby *, s32, s32, s32);
extern void func_L01_003D2B98(void);
extern Moby *func_0043DAF0(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);

static __inline__ void add_xyz(vu0_q *d, vu0_q *s) {
    *d = vu0_add_xyz(*d, *s);
}

void func_L01_005A07A8(void *owner, vu0_q origin, f32 radius, s32 count, s32 mode, vu0_q vorigin, f32 speed, f32 low, f32 high, s32 color, Vec *fixed, s32 extra) {
    Vec rotation;
    vu0_q velocity;
    vu0_q position;
    Moby *effect;
    Part *payload;
    s32 variant;
    s32 r, g, b, t;
    u32 packed;
    s32 i;
    f32 life;

    for (i = 0; i < count; i++) {
        func_004726D8(&velocity, 0.0f, speed * 0.016666668f);
        add_xyz(&velocity, &vorigin);
        func_004726D8(&position, 0.0f, radius);
        add_xyz(&position, &origin);
        { Vec *q = &rotation; f32 x = func_00472690(); f32 z = func_00472690(); q->x = x; q->y = 0.0f; q->z = z; q->w = 0.0f; }
        if (fixed != 0)
            rotation = *fixed;
        variant = func_00472560(4);
        life = func_004725D8(10.0f, 20.0f);
        effect = func_0043DAF0(owner, mode ? 2 : 1, 0x1C32, variant, position, &rotation, velocity, 0xFF, life,
                               func_004725D8(10.0f, 20.0f), extra, 0, 0x80, 0);
        if (effect != 0) {
            effect->update = func_L01_003D2B98;
            r = color & 0xFF;
            t = (u32)color >> 24;
            effect->scale = *(f32 *)(effect->cls + 0x24) * func_004725D8(low, high);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            payload = effect->part;
            func_004700B0(effect, r, g, b);
            effect->alpha = t;
            if (r != g || r != b)
                t = 1;
            else
                t = 0;
            packed = t << 24;
            packed |= b << 16;
            packed |= g << 8;
            packed |= r;
            payload->color = packed;
        }
    }
}
