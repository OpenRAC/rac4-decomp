/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012D4D8 (NTSC-U func_0012D4D8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void *func_001384E0(void);
extern void func_00127600(int n);
extern void func_001268A0(int n, int id);
extern s32 func_00126880();
extern void func_00127668();
/* Installs or removes (null) the vertical sync callback and returns the previous one. */
s32 sceGsSyncVCallback(s32 callback) {
    u8 *param;
    s32 previous;
    param = func_001384E0();
    previous = *(s32 *)(param + 8);
    if (callback == 0) {
        func_00127600(2);
        func_001268A0(2, *(s32 *)(param + 0xC));
        *(s32 *)(param + 0xC) = 0;
        *(s32 *)(param + 8) = 0;
    } else {
        if (previous != 0) {
            func_00127600(2);
            func_001268A0(2, *(s32 *)(param + 0xC));
        }
        *(s32 *)(param + 8) = callback;
        *(s32 *)(param + 0xC) = func_00126880(2, callback, -1);
        func_00127668(2);
    }
    return previous;
}
