#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_0034B8A8 (src/us/levels/func_L01_0034B8A8.c, GPL-3.0), the same code in both games. */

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
} ViewFog;
extern ViewFog view_fog;
extern void view_setup_projection(void);
/* Starts a fog flash from a blast: stores the strength and a 30 frame timer in the given private
   data, sets the view fog to white with a distance that grows with the strength, and applies it. */
void blast_fog_flash_start(u8 *vars, f32 strength) {
    f32 far_distance;
    *(s32 *)(vars + 0x4C) = 30;
    *(f32 *)(vars + 0x48) = strength;
    far_distance = strength * 1024.0f * 0.4f;
    view_fog.near_value = 255.0f;
    view_fog.far_distance = far_distance;
    view_fog.far_value = 100.0f;
    view_fog.near_distance = 0;
    view_fog.red = 255;
    view_fog.green = 255;
    view_fog.blue = 255;
    view_setup_projection();
}
