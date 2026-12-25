/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Moby {
    u8 pad0[0xAC];
    u8 *vars;
    u8 padB0[0xC];
    s16 kind;
} Moby;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
} Shot;

typedef struct {
    s16 f0;
    u8 f2;
} Settings;

extern Settings D_0021DE34;
extern s32 D_0021E824;
extern u8 D_L01_003BDC60[];
s32 D_00222524 = 0x80404040;

extern s32 func_001633D0(void);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Shot *func_L01_004289F0(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, s32, f32, f32);
extern void func_L01_00428BB0(Shot *, s32);
extern void func_L01_00428BE0(Shot *, s32);
extern void func_L01_00428BF0(Shot *, s32);
extern void func_L01_00428C00(Shot *, s32);
extern void func_L01_00441588(Moby *, vu0_q, f32, f32, s32, s32, s32, s32, f32);

/* Fires a shot from a position along a direction, turned to a random side, and sets its options, its sound and its flash. */
Shot *func_L01_004E9C68(Moby *moby, s32 bone, vu0_q position, vu0_q step, s32 *link, u8 *target, s32 life) {
    u8 *vars = moby->vars;
    u8 *weapon = *(u8 **)(vars + 0x2E0);
    s32 id = -1;
    s32 side;
    s32 color;
    Shot *shot;
    Moby *other;

    if (target != 0) {
        id = *(s32 *)(target + 0x30);
    }
    side = -1;
    if (!(func_001633D0() & 3)) {
        side = 1;
    }
    shot = func_L01_004289F0(&position, &step, moby, side, &D_00222524, life, id, 6.0f, *(f32 *)(weapon + 0x318));
    if (shot != 0) {
        if (D_0021E824 != 1) {
            if (D_0021DE34.f2) {
                func_L01_00428C00(shot, 0xC00);
            } else {
                func_L01_00428C00(shot, 0x800);
            }
        }
        func_L01_00428BB0(shot, 0);
        func_L01_00428BE0(shot, *(s32 *)(weapon + 0x30C));
        func_L01_00428BF0(shot, 0x3C);
        if (link != 0) {
            shot->f90 = *link;
        }
        sound_play_moby(1, 0, moby);
        color = *(s32 *)((*(s32 *)(weapon + 0x30C) << 4) + D_L01_003BDC60);
        func_L01_00441588(moby, vu0_axis_w(), 0.75f, 0.75f, 0, bone, color | 0x40000000, color | 0x80000000, 1.0f);
        other = *(Moby **)(vars + 0x320);
        if (other != 0 && other->kind == 0x20EC) {
            func_L01_00428C00(shot, 1);
        }
    }
    return shot;
}
