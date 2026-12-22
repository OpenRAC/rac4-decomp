#include "common.h"
/* The UI ID construction follows src/game/0049E048.c. */

extern s32 func_00506B70(u32);
extern s32 func_00504F68(u32, s32);
extern s32 func_00430E80(u32);
extern s32 func_00505DD0(u32, s32);
extern s32 func_004A06F8(u32);
extern s32 func_005048B8(s32, f32, f32);
extern s32 func_005054F8(u32, s32);
extern s32 func_005058E0(u32, f32, f32);

void func_0049C620(u32 parent, s32 group) {
    s32 i;
    func_00506B70((group << 6) + 0x100001);
    for (i=0; i<4; i++) {
        func_00506B70((group << 6) + (0x100002 + (i << 3)));
        func_00504F68((group << 6) + (0x100002 + (i << 3)), 0);
        func_00430E80((group << 6) + (0x100003 + (i << 3)));
        func_00505DD0((group << 6) + (0x100002 + (i << 3)), (group << 6) + (0x100003 + (i << 3)));
        func_004A06F8((group << 6) + (0x100004 + (i << 3)));
        func_005048B8((group << 6) + (0x100004 + (i << 3)), 0.0040000001900f, 0.0053333202377f);
        func_00505DD0((group << 6) + (0x100002 + (i << 3)), (group << 6) + (0x100004 + (i << 3)));
        func_00430E80((group << 6) + (0x100005 + (i << 3)));
        func_005054F8((group << 6) + (0x100005 + (i << 3)), 0x7536);
        func_005058E0((group << 6) + (0x100005 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        func_00505DD0((group << 6) + (0x100002 + (i << 3)), (group << 6) + (0x100005 + (i << 3)));
        func_00430E80((group << 6) + (0x100006 + (i << 3)));
        func_005054F8((group << 6) + (0x100006 + (i << 3)), 0x7537);
        func_005058E0((group << 6) + (0x100006 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        func_00505DD0((group << 6) + (0x100002 + (i << 3)), (group << 6) + (0x100006 + (i << 3)));
        func_00505DD0((group << 6) + 0x100001, (group << 6) + (0x100002 + (i << 3)));
    }
    func_00505DD0(parent, (group << 6) + 0x100001);
}
