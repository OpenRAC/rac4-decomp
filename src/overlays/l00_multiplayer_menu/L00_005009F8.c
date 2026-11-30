#include "common.h"

// Call func_L00_004F84C8(0x14, 0xC6, 0x22, 0, 0) and return 0.

extern void func_L00_004F84C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_L00_005009F8(void *connection) {
    func_L00_004F84C8(0x14, 0xC6, 0x22, 0, 0);
    return 0;
}
