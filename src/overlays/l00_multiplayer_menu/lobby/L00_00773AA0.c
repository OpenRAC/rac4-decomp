#include "common.h"
#include "names/core.h"

s32 libc_memset(void *, s32, s32);
s32 func_15C728(s32);
s32 func_L00_007744B0(s32);
extern s32 D_211F68_[];
#define D_211F68 (D_211F68_[0])

/* Clears the 0x168 bytes at D_211F68, calls func_15C728 and func_L00_007744B0 with the lobby. */
void func_L00_00773AA0(s32 lobby) {
    libc_memset(&D_211F68, 0, 0x168);
    func_15C728(0);
    func_L00_007744B0(lobby);
}
