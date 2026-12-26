/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} PointLight;
typedef struct {
    u8 pad00[0x10];
    s32 state;
    u8 pad14[0xC];
    vu0_q position;
} PointLightCache;

s32 D_0021E910 = 0x3f800000;
extern f32 camera_yaw[];
extern vu0_q D_002453C0[];
extern PointLight point_lights[];
extern PointLightCache point_light_state[];
extern f32 angle_add(f32, f32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void point_light_collect_instances(s32);
extern void point_light_refresh(s32);

static __inline__ f32 distance(vu0_q b, vu0_q a) {
    vu0_q saved[2], delta, sum, root;

    delta = vu0_sub_xyz(a, b);
    sum = vu0_reduce_scheduled_xyz(vu0_square(delta), vu0_ones());
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

static __inline__ s32 moved(PointLight *light, PointLightCache *cache) {
    s32 r = 0;
    f32 d = distance(cache->position, light->position);
    if (1.0f < d ||
        1.0f < __builtin_fabsf(*(f32 *)((u8 *)light + 0x1C) - *(f32 *)((u8 *)cache + 0x2C)))
        r = 1;
    return (u8)r;
}

/* Sets the sun direction from the camera angle and, for each of 8 point lights that moved or
   changed radius by more than 1, rebuilds its lists of lit instances. */
void point_lights_update(void) {
    f32 angle, x, y;
    s32 i;
    D_002453C0[0] = *(vu0_q *)&D_0021E910;
    angle = angle_add(camera_yaw[0], -0.8f);
    x = math_cos(angle) * 0.866f;
    y = math_sin(angle) * 0.866f;
    {
        u64 zw = vu0_pair_const(0xBF000000, 0);
        D_002453C0[1] = vu0_pack(vu0_pair_floats(x, y), zw);
    }
    for (i = 0; i < 8; i++) {
        PointLight *light = &point_lights[i];
        PointLightCache *cache = &point_light_state[i];
        if (cache->state != 0) {
            if (moved(light, cache)) {
                cache->position = light->position;
                if (cache->state == 1) {
                    point_light_collect_instances(i);
                    cache->state = 2;
                } else if (cache->state == 2) {
                    point_light_refresh(i);
                }
            }
        }
    }
}
