#include "common.h"

extern void func_00528078(u8 *object, s32 bit);
extern u8 D_00171DB8[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021DE40;
extern const s32 D_003D3E88[];
extern s32 D_0023F380[];
extern s16 D_0023F3A8[];

/* Queue the message for this bit when idle, then mark the bit for the team. */
void func_00528118(u8 *object, s32 bit)
{
    if (D_0021EE54 == 0 && D_0021EE58 == 0) {
        return;
    }
    if (D_00171DB8[5] == 0) {
        return;
    }
    if (object[0x266D] == 0) {
        return;
    }
    if (D_0021DE40 < 10) {
        return;
    }
    if (D_0023F380[0] == 1) {
        return;
    }
    if (D_0023F3A8[2] > 0) {
        return;
    }
    D_0023F380[5] = D_003D3E88[bit * 2 + 1];
    D_0023F380[2] = D_003D3E88[bit * 2];
    func_00528078(object, bit);
}
