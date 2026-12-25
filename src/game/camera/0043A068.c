#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 cameras[];
extern f32 D_002372F0[];
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void func_00447BA8(void);

/* Resets the field of view of a player's camera to 1.11 radians, updates the projection, and
   restores the zoom settings. */
void func_0043A068(s32 player)
{
    u8 *camera;
    f32 half_tangent;

    camera = cameras + player * 0x470;
    camera[0x449] = 0;
    *(f32 *)(camera + 0x434) = 1.11002934f;
    *(f32 *)(camera + 0x438) = 1.11002934f;
    half_tangent = math_sin(0.55501467f);
    half_tangent /= math_cos(0.55501467f);
    D_002372F0[0] = half_tangent;
    func_00447BA8();
    *(f32 *)(camera + 0x43C) = 0.005f;
    *(f32 *)(camera + 0x440) = 0.2f;
    *(s32 *)(camera + 0x430) = 0;
    *(s32 *)(camera + 0x444) = 0;
}
