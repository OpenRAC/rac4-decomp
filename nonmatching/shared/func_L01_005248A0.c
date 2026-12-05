/* Not matching yet: SIZE ours 280 / retail 288 (tools/try_func.py func_L01_005248A0 --diff). Not part of the build. */
#include "common.h"

extern u8 *D_222990;
extern s32 D_0021EBD8;
extern s32 D_0021DE10;
extern u8 D_1F87F0[];
extern u8 D_0021EBF1;
extern s32 *func_L01_00584068(s32);

s32 func_L01_005248A0(u8 *arg0, u8 *arg1) {
    s32 *obj = *(s32 **)(D_222990 + *(s16 *)(arg0 + 0x84) * 0x20 + 0x1C);
    s16 kind = *(s16 *)(arg1 + 0x86);
    s32 *entry;
    s32 idx;
    s32 flags;

    if (*(u8 *)((u8 *)obj + 0x2C) != 0) {
        return 0;
    }
    if (*(s32 *)((u8 *)obj + 0x20) == -1) {
        if (D_0021EBD8 != 0) {
            return 0;
        }
    } else {
        idx = D_0021EBD8;
        if (idx == -1) {
            return 0;
        }
        entry = func_L01_00584068(idx);
        flags = D_1F87F0[D_0021EBD8 * 0xC + ((D_0021DE10 - 1) % 20) * 0x304 + 8];
        if (((flags >> 2) & 1) == 0 || D_0021EBF1 != 0) {
            if (*(s32 *)((u8 *)obj + 0x20) != *entry) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (kind == 0x13) {
        return 0;
    }
    *(s32 *)(arg0 + 0x9C) = 0;
    *(s32 *)(arg0 + 0xA0) = 0;
    return 1;
}
