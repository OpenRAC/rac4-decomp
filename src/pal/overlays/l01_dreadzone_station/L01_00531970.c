/* cflags: -G16 */
#include "pal/station_effect_timers.h"
#include "names/pal/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[3];
    u8 x23;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 x34;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x1F0 - 0x78];
    Moby *x1F0;
} Arena;

extern Arena scripted_scene;
s32 D_0021E304 = 0;

extern void func_L01_0052F9B0(u128, f32);
extern void func_L01_0052FB20(u128, f32);
extern s32 func_00453CE8(s32 *);

void func_L01_00531970(void) {
    s32 i;

    scripted_scene.x1F0->x34 |= 0x2000;
    if (scripted_scene.x74 == 0x10B) {
        D_0021E304 = 0x32;
    }
    if (D_00222B60[0] >= 0.0f) {
        D_00222B60[0] = D_00222B60[0] - 0.05f;
    }
    if (D_0021E304 == 0) {
        if (scripted_scene.x1F0->x23 != 0x7F) {
            scripted_scene.x1F0->x23 += 4;
        }
    }
    if (D_0021E304 > 0) {
        scripted_scene.x1F0->x31 = 0;
        scripted_scene.x1F0->x23 = 0;
        if (scripted_scene.x74 % 10 == 0) {
            for (i = 0; i < 200; i++) {
                func_L01_0052F9B0(scripted_scene.x1F0->x10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x4B - D_0021E304) / 8) * 0.5f; i++) {
            func_L01_0052FB20(scripted_scene.x1F0->x10, 1.0f);
        }
        if (func_00453CE8(&D_0021E304)) {
            D_00222B60[0] = 0.6f;
            scripted_scene.x1F0->x31 = 1;
            scripted_scene.x1F0->x23 = 3;
        }
    }
}
