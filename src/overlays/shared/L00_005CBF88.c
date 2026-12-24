/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Light;
typedef struct {
    u8 pad00[0x10];
    s32 state;
    u8 pad14[0xC];
    vu0_q position;
} LightCache;

s32 D_0021E910 = 0x3f800000;
extern f32 D_0022C9D8[];
extern vu0_q D_002453C0[];
extern Light D_00245480[];
extern LightCache D_00245580[];
extern f32 func_00453B10(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern void func_L00_005CC150(s32);
extern void func_L00_005CC320(s32);

static __inline__ f32 distance(vu0_q b, vu0_q a) {
    vu0_q saved[2], delta, sum, root;

    delta = vu0_sub_xyz(a, b);
    sum = vu0_reduce_scheduled_xyz(vu0_square(delta), vu0_ones());
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

static __inline__ s32 moved(Light *light, LightCache *cache) {
    s32 r = 0;
    f32 d = distance(cache->position, light->position);
    if (1.0f < d ||
        1.0f < __builtin_fabsf(*(f32 *)((u8 *)light + 0x1C) - *(f32 *)((u8 *)cache + 0x2C)))
        r = 1;
    return (u8)r;
}

/* Sets the sun direction and rebuilds the point lights that moved. */
void func_L00_005CBF88(void) {
    f32 angle, x, y;
    s32 i;
    D_002453C0[0] = *(vu0_q *)&D_0021E910;
    angle = func_00453B10(D_0022C9D8[0], -0.8f);
    x = func_00453928(angle) * 0.866f;
    y = func_00453940(angle) * 0.866f;
    {
        u64 zw = vu0_pair_const(0xBF000000, 0);
        D_002453C0[1] = vu0_pack(vu0_pair_floats(x, y), zw);
    }
    for (i = 0; i < 8; i++) {
        Light *light = &D_00245480[i];
        LightCache *cache = &D_00245580[i];
        if (cache->state != 0) {
            if (moved(light, cache)) {
                cache->position = light->position;
                if (cache->state == 1) {
                    func_L00_005CC150(i);
                    cache->state = 2;
                } else if (cache->state == 2) {
                    func_L00_005CC320(i);
                }
            }
        }
    }
}
