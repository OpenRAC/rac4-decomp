/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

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

extern u8 cheat_values[8];
extern s32 D_0021EE54;
extern u8 D_L01_003BDE20[];
s32 D_L01_002225D4 = 0x80404040;

extern s32 func_001633D8(void);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern Shot *func_L01_00429658(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, s32, f32, f32);
extern void func_L01_00429818(Shot *, s32);
extern void func_L01_00429848(Shot *, s32);
extern void func_L01_00429858(Shot *, s32);
extern void func_L01_00429868(Shot *, s32);
extern void func_L01_004425F0(Moby *, vu0_q, f32, f32, s32, s32, s32, s32, f32);

/* Fires a shot from a position along a direction, turned to a random side, and sets its options, its sound and its flash. */
Shot *func_L01_004EBC30(Moby *moby, s32 bone, vu0_q position, vu0_q step, s32 *link, u8 *target, s32 life) {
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
    if (!(func_001633D8() & 3)) {
        side = 1;
    }
    shot = func_L01_00429658(&position, &step, moby, side, &D_L01_002225D4, life, id, 6.0f, *(f32 *)(weapon + 0x318));
    if (shot != 0) {
        if (D_0021EE54 != 1) {
            if (cheat_values[6]) {
                func_L01_00429868(shot, 0xC00);
            } else {
                func_L01_00429868(shot, 0x800);
            }
        }
        func_L01_00429818(shot, 0);
        func_L01_00429848(shot, *(s32 *)(weapon + 0x30C));
        func_L01_00429858(shot, 0x32);
        if (link != 0) {
            shot->f90 = *link;
        }
        func_004E2EF0(1, 0, moby);
        color = *(s32 *)((*(s32 *)(weapon + 0x30C) << 4) + D_L01_003BDE20);
        func_L01_004425F0(moby, vu0_axis_w(), 0.75f, 0.75f, 0, bone, color | 0x40000000, color | 0x80000000, 1.0f);
        other = *(Moby **)(vars + 0x320);
        if (other != 0 && other->kind == 0x20EC) {
            func_L01_00429868(shot, 1);
        }
    }
    return shot;
}
