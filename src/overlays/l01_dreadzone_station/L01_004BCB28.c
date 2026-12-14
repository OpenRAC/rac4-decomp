#include "common.h"

extern s32 func_L00_005C9710(s32);
extern u8 D_003AADF8[];

// Look up a 16-byte table entry by the index at (obj->0xAC)->0xC; return whether its id is set and func_L00_005C9710 accepts it.
s64 func_L01_004BCB28(u8 *obj) {
    u8 *entry = D_003AADF8 + (*(s32 *)(*(u8 **)(obj + 0xAC) + 0xC) << 4);
    s64 result = 0;
    if (*(s32 *)entry != -1) {
        s32 accepted = func_L00_005C9710(*(s16 *)entry) != 0;
        do { result = accepted; } while (0);
    }
    return result;
}
