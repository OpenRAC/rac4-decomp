#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    u8 _p0[0xB0];
    vu0_q fB0;
    f32 fC0;
    f32 fC4;
    u8 _pC8[0x3D6 - 0xC8];
    s16 f3D6;
    u8 _p3D8[0x25C4 - 0x3D8];
    f32 f25C4;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 _p25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 _p25D8[0x2659 - 0x25D8];
    u8 f2659;
    u8 _p265A[0x266D - 0x265A];
    u8 f266D;
    u8 _p266E[0x2F10 - 0x266E];
    s32 f2F10;
} Type1;

extern f32 D_0021DE74;
extern f32 seconds_per_frame;
extern s32 game_frame_count;
extern u8 D_00220579;

extern f32 angle_spring_step(f32 *position, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit);
extern void hero_rotate(Type1 *, f32, f32, f32);
extern void func_L00_006C9DA0(Type1 *);

// Picks the mode (1 while +0x3D6 is set, else +0x2659). Mode 0 returns early for some +0x25CC/+0x25D4
// values, or when +0x266D is clear, D_00220579 is set and +0x2F10 & 7 differs from `game_frame_count` & 7; else it
// eases +0xC0 and +0xC4 towards zero with `angle_spring_step` and applies them with `hero_rotate`.
// Modes 1 and 2 call func_L00_006C9DA0.
void func_L00_006C9FD0(Type1 *p)
{
    s32 mode;
    s32 cc;
    vu0_q v;

    mode = p->f2659;
    if (p->f3D6 != 0) {
        mode = 1;
    }
    switch (mode) {
    case 0:
        cc = p->f25CC;
        if (cc == 0x24 || cc == 0x25) {
            return;
        }
        if (p->f25D4 == 0x11 || cc == 0x76 || cc == 0x30 || cc == 0x2C || cc == 0x2B) {
            return;
        }
        if (p->f266D == 0 && D_00220579 != 0) {
            if ((p->f2F10 & 7) != (game_frame_count & 7)) {
                return;
            }
        }
        v = p->fB0;
        angle_spring_step((f32 *)&v, &p->fC0, 0, 0.0f, D_0021DE74 * 0.015f * p->f25C4,
                      D_0021DE74 * 0.3f * p->f25C4, seconds_per_frame * 5.2359877f * p->f25C4);
        angle_spring_step((f32 *)&v + 1, &p->fC4, 0, 0.0f, D_0021DE74 * 0.015f * p->f25C4,
                      D_0021DE74 * 0.3f * p->f25C4, seconds_per_frame * 5.2359877f * p->f25C4);
        hero_rotate(p, p->fC0, p->fC4, 0.0f);
        break;
    case 1:
    case 2:
        func_L00_006C9DA0(p);
        break;
    }
}
