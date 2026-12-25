#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

s32 D_L01_00222718 = -2143272896;
extern s32 func_001633D8(void);
extern s32 func_L01_00429658(u8 *, u8 *, u8 *, s32, u8 *, s32, f32, f32, u32);
extern void func_L01_00428C00(s32, s32);
extern void func_L01_00428BB0(s32, s32);
extern s32 level_shot_color;
extern void func_L01_00428BE0(s32, s32);
extern void func_L01_00428BF0(s32, s32);
extern s32 sound_play_moby(s32, s32, u8 *);
extern u8 D_L01_003BDE20[];
extern void func_L01_004425F0(u8 *, vu0_q, f32, f32, s32, s32, s32, s32, f32);

/* Fires a shot between two points, one time in four with the opposite sign, colored by the
   level's shot color, with a sound and a flash. Returns the shot, or 0. */
s32 func_L01_004FE4D0(u8 *moby, s32 joint, vu0_q arg2, vu0_q arg3) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    u8 *vars;
    s32 value2;
    s32 shot;
    s32 color;

    *(vu0_q *)(scratch + 0x10) = arg3;
    *(vu0_q *)(scratch) = arg2;
    vars = *(u8 **)(moby + 0xAC);
    value2 = func_001633D8();
    shot = func_L01_00429658(scratch, (scratch + 0x10), moby, ((value2 & 3) == 0 ? 1 : -1), ((u8 *)&D_L01_00222718), -1, 6.0f, (f32)(*(u8 *)(vars + 0x58)), -1);
    if (shot != 0) {
        func_L01_00428C00(shot, 0x801);
        func_L01_00428BB0(shot, 0);
        func_L01_00428BE0(shot, level_shot_color);
        func_L01_00428BF0(shot, 50);
        sound_play_moby(1, 0, moby);
        color = *(s32 *)(((s32)((u32)(level_shot_color) << 4) + D_L01_003BDE20));
        func_L01_004425F0(moby, vu0_axis_w(), 0.75f, 0.75f, 0, joint, (color | 0x40000000), (color | 0x80000000), 1.0f);
    }
    return shot;
}
