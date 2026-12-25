/* cflags: @divpad */
/* Ported from func_L01_0034C378 in OpenRAC rac3-decomp (src/levels/shared/L01_00348620.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x228];
    s32 near_distance;
    f32 far_distance;
    u8 pad230[8];
    f32 near_value;
    f32 far_value;
    u8 pad240[0x10];
    s32 red;
    s32 green;
    s32 blue;
} ViewFogSettings;
extern ViewFogSettings view_fog;
extern void func_00546B38(void);

extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_distance;
extern f32 level_fog_far_distance;
extern f32 level_fog_near_value;
extern f32 level_fog_far_value;
/* While the flash timer at +0x4C runs, counts it down and blends the view fog between the
   level's fog and the flash (white, sized by the strength at +0x48), then applies it. */
void blast_fog_flash_update(u8 *vars)
{
    extern void func_0055D148(s32 *);
    extern void func_00546B38(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(vars + 0x4C) > 0) {
        func_0055D148((s32 *)(vars + 0x4C));
        t = (f32)*(s32 *)(vars + 0x4C) / 30.0f;
        r = level_fog_red;
        g = level_fog_green;
        b = level_fog_blue;
        a = level_fog_near_distance;
        x = level_fog_far_distance;
        y = level_fog_near_value;
        z = level_fog_far_value;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        view_fog.red = (s32)r;
        view_fog.green = (s32)g;
        view_fog.blue = (s32)b;
        *(f32 *)&view_fog.near_distance = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(vars + 0x48) * 1024.0f * 0.4f - x) * t;
        view_fog.near_value = y;
        view_fog.far_value = z;
        view_fog.far_distance = x;
        func_00546B38();
    }
}
