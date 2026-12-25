/* cflags: -G16 */
#include "pal/station_effect_timers.h"
#include "names/pal/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 _p0[0x10];
    u128 x10;
    u8 _p20[3];
    u8 x23;
    u8 _p24[0x31 - 0x24];
    u8 x31;
} Moby;

typedef struct Vars {
    u8 _p0[0x74];
    s32 x74;
    u8 _p78[0x1F0 - 0x78];
    Moby *x1F0;
    u8 _p1F4[0x1FC - 0x1F4];
    Moby *x1FC;
} Vars;

extern Vars scripted_scene;
s32 D_0021E304 = 0;

extern void func_L00_00597628(s32, s32, s32, s32);
extern void func_L01_0052F9B0(u128, f32);
extern void func_L01_0052FB20(u128, f32);
extern s32 func_00453CE8(s32 *);

void func_L01_00531700(void)
{
    s32 i;

    func_L00_00597628(2, 0x4B, 0, 0);
    if (scripted_scene.x74 == 1) {
        D_0021E304 = 0x32;
    }
    if (D_00222B60[0] >= 0.0f) {
        D_00222B60[0] -= 0.05f;
    }
    if (D_0021E304 == 0) {
        if (scripted_scene.x1F0->x23 != 0x7F) {
            scripted_scene.x1F0->x23 += 4;
        }
        scripted_scene.x1FC->x23 = scripted_scene.x1F0->x23;
    }
    if (D_0021E304 > 0) {
        scripted_scene.x1F0->x31 = 0;
        scripted_scene.x1F0->x23 = 0;
        scripted_scene.x1FC->x31 = 0;
        scripted_scene.x1FC->x23 = 0;
        if (scripted_scene.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_0052F9B0(scripted_scene.x1F0->x10, 1.0f);
            }
        }
        for (i = 0; i < ((75 - D_0021E304) / 8) * 0.5f; i++) {
            func_L01_0052FB20(scripted_scene.x1F0->x10, 1.0f);
        }
        if (func_00453CE8(&D_0021E304) != 0) {
            D_00222B60[0] = 0.6f;
            scripted_scene.x1F0->x31 = 1;
            scripted_scene.x1F0->x23 = 3;
            scripted_scene.x1FC->x31 = 1;
            scripted_scene.x1FC->x23 = 3;
        }
    }
}
