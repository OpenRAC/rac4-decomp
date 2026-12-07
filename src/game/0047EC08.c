#include "common.h"

void *func_00510BE8();

/* Returns 1 when the object's byte at 0x2E4 equals the word at 0x2F14 of func_00510BE8's result and its type field at 0xBC is 0x2075, otherwise 0. */
s32 func_0047EC08(s32 arg0, void *arg1) {
    s32 var_s1;
    void *temp_v0;
    u32 word;
    s32 byte;

    var_s1 = 0;
    if (arg1 == NULL) {
        return 0;
    }
    temp_v0 = func_00510BE8();
    if (temp_v0 == NULL) {
        return 0;
    }
    word = *(u32 *)((u8 *)temp_v0 + 0x2F14);
    if (*(s16 *)((u8 *)arg1 + 0xBC) == 0x2075) {
        byte = *(u8 *)(*(u8 **)((u8 *)arg1 + 0xAC) + 0x2E4);
        var_s1 = byte == word;
    }
    return var_s1;
}
