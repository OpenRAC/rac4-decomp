/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"

extern void func_L00_005E0CE0(void *a, s32 b, s32 c, s32 d, f32 e);
extern s32 func_L00_005E60D0(s32, s32);
extern s32 func_L00_005F8E68(u8 *p);
typedef int u128 __attribute__((mode(TI)));

/* Keeps the target's attached part (probably a shield) at its position and rotation, flickers
   the part's alpha and grows its scale up to 1.03 times the class scale. */
void lesson_target_update_shield(u8 *moby) {
    u8 *vars;
    u8 *shield;
    u8 *table;
    s32 alpha, random;
    f32 scale;

    vars = *(u8 **)(moby + 0xAC);
    shield = *(u8 **)(vars + 0x290);
    if (shield != 0) {
        *(u128 *)(shield + 0x10) = *(u128 *)(moby + 0x10);
        shield = *(u8 **)(vars + 0x290);
        *(u128 *)(shield + 0xF0) = *(u128 *)(moby + 0xF0);
        table = *(u8 **)(*(u8 **)(vars + 0x290) + 0x24);
        table += moby[0x54] * 4;
        func_L00_005E0CE0(*(u8 **)(vars + 0x290),  *(s32 *)(table + 0x48), moby[0x54], 0, *(f32 *)(moby + 0x44));
        random = func_L00_005E60D0(-9, 9);
        alpha = (s32)((f32)moby[0x23] * 0.3f) + random;
        if (alpha >= 256)
            alpha = 255;
        if (alpha < 0)
            alpha = 0;
        *(u8 *)(*(u8 **)(vars + 0x290) + 0x23) = alpha;
        *(f32 *)(vars + 0x294) = *(f32 *)(vars + 0x294) + 0.02f;
        if (func_L00_005F8E68(moby) != 1 && moby[0x20] != 4) {
            scale = *(f32 *)(vars + 0x294);
            scale = 1.03f < scale ? 1.03f : scale;
            *(f32 *)(vars + 0x294) = scale;
        }
        *(f32 *)(*(u8 **)(vars + 0x290) + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(vars + 0x294);
        *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(vars + 0x294);
    }
}
