#include "common.h"
#include "names/level_01.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0021E824;
f32 throw_aim_max_range = 1.0f;
f32 throw_min_range = 1.0f;
f32 throw_gravity = 1.0f;
f32 player_throw_speed = 1.0f;
f32 D_00220F78 = 1.0f;
extern void func_004E9498(f32, f32, f32, f32, void *, void *, void *, s32, s32);
extern s32 func_L01_00635CA8(f32, void *, void *, void *, void *, void *, void *, s32, s32, s32, s32);

/* Solves the velocity of a throw from the given start toward the stored target, then flies it
   ahead and stores whether it hits, where, and the surface direction. */
void func_L01_0040AC50(u8 *moby, u8 *hero, u128 start) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 max_range = 6.5f;
    u128 origin = start;
    if (*(s32 *)(hero + 0x1AE0) != 0) {
        max_range = throw_aim_max_range;
    }
    if (D_0021E824 == 1) {
        func_004E9498(throw_min_range, max_range, D_00220F78 * 0.016666668f, throw_gravity * 0.00027777778f, hero, vars + 0x20, &origin, *(s32 *)(vars + 0x44), 0);
    } else {
        func_004E9498(throw_min_range, max_range, player_throw_speed * 0.016666668f, throw_gravity * 0.00027777778f, hero, vars + 0x20, &origin, *(s32 *)(vars + 0x44), 0);
    }
    *(s32 *)(vars + 0x34) = func_L01_00635CA8(throw_gravity * 0.00027777778f, hero, &origin, vars + 0x20, vars, vars + 0x10, moby, 1, 0, 0, 0);
}
