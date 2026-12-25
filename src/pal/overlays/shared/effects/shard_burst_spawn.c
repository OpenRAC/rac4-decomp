/* cflags: -mvu0-use-vf0-vf2 */
/* C adapted from OpenRAC/rac3-decomp func_L02_00429840. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern void func_00472FB8(void *, f32, f32);
extern f32 func_00472F70(void);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00470990(Moby *, s32, s32, s32);
extern void func_L01_003D2EF0(void);
extern Moby *moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);

static __inline__ void add_xyz(vu0_q *d, vu0_q *s) {
    *d = vu0_add_xyz(*d, *s);
}

/* Throws count shards from random points within radius of origin, each with a random velocity
   added to vorigin, random spin, size in low..high and the given color; fixed, if given,
   replaces the random rotation. */
void shard_burst_spawn(void *owner, vu0_q origin, f32 radius, s32 count, s32 mode, vu0_q base_velocity, f32 speed, f32 min_scale, f32 max_scale, s32 color, Vec *fixed_rotation, s32 extra) {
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
        func_00472FB8(&velocity, 0.0f, speed * 0.020000001f);
        add_xyz(&velocity, &base_velocity);
        func_00472FB8(&position, 0.0f, radius);
        add_xyz(&position, &origin);
        { Vec *q = &rotation; f32 x = func_00472F70(); f32 z = func_00472F70(); q->x = x; q->y = 0.0f; q->z = z; q->w = 0.0f; }
        if (fixed_rotation != 0)
            rotation = *fixed_rotation;
        variant = func_00472E40(4);
        life = func_00472EB8(10.0f, 20.0f);
        effect = moby_spawn_debris(owner, mode ? 2 : 1, 0x1C32, variant, position, &rotation, velocity, 0xFF, life,
                               func_00472EB8(10.0f, 20.0f), extra, 0, 0x80, 0);
        if (effect != 0) {
            effect->update = func_L01_003D2EF0;
            r = color & 0xFF;
            t = (u32)color >> 24;
            effect->scale = *(f32 *)(effect->cls + 0x24) * func_00472EB8(min_scale, max_scale);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            payload = effect->part;
            func_00470990(effect, r, g, b);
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
