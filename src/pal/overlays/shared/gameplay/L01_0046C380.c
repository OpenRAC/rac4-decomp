/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern u8 *D_00298B50[];

extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00472FB8(vu0_q *, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *func_L01_005CE1B8(vu0_q *, s32, u8, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_type_3c(vu0_q, vu0_q, s32, s32, u8, s32, s32, s32, f32);

/* Spawns the object's sparkle and glow, and on odd frames a drifting speck while the object is in state 0 or 3. */
void func_L01_0046C380(u8 *moby) {
    vu0_q spot;
    u8 *glow;
    s32 life;
    s32 colour;
    vu0_q at;
    vu0_q none;

    if (func_00472E40(0x7D) == 0) {
        func_00493E80((vu0_q *)(moby + 0x10), 0x1E, 2.0f, 0.5f, 0x60204080, 0x10, func_00472E40(1) ? -4 : 4, 0, 0.0f, 0);
    }
    glow = func_L01_005CE1B8((vu0_q *)(moby + 0x10), 0x90204080, 0, 0, 0, 2, 0, 0, 0.6f);
    if (glow != 0) {
        glow[2] = *D_00298B50[0];
    }
    if (game_frame_count & 1) {
        if (moby[0x20] == 0 || moby[0x20] == 3) {
            func_00472FB8(&spot, 0.0f, 0.05f);
            spot = vu0_add_xyz(spot, *(vu0_q *)(moby + 0x10));
            life = func_00472E70(0x21, 0x4b);
            colour = func_00454480(0x60004040, 0x60202040, func_00472EB8(0.0f, 1.0f));
            at = *(vu0_q *)(moby + 0x10);
            none = vu0_zero_held();
            particle_spawn_type_3c(at, none, colour, life, func_00472E40(0x100), 0, 0x40, 0, 0.125f);
        }
    }
}
