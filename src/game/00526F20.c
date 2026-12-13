#include "common.h"

extern void func_00526E80(u8 *object, s32 bit);
extern u8 D_00171D38[];
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021DDB8;
extern const s32 D_003D3E48[];
extern s32 D_0023F280[];
extern s16 D_0023F2A8[];

/* Queue the message for this bit when idle, then mark the bit for the team. */
void func_00526F20(u8 *object, s32 bit)
{
    if (D_0021EDD4 == 0 && D_0021EDD8 == 0) {
        return;
    }
    if (D_00171D38[5] == 0) {
        return;
    }
    if (object[0x266D] == 0) {
        return;
    }
    if (D_0021DDB8 < 10) {
        return;
    }
    if (D_0023F280[0] == 1) {
        return;
    }
    if (D_0023F2A8[2] > 0) {
        return;
    }
    D_0023F280[5] = D_003D3E48[bit * 2 + 1];
    D_0023F280[2] = D_003D3E48[bit * 2];
    func_00526E80(object, bit);
}
