/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124C50 (NTSC-U func_00124C50, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void func_00126C50(s32 *);
extern void func_00126C40(s32 *);
/* Tests whether bits 13 to 15 of a coprocessor 0 status value can be changed; returns 1 when
   they read back as zero after writing, meaning the kernel patch is needed. */
s32 PatchIsNeeded(void) {
    s32 saved;
    u32 probe;
    func_00126C50(&saved);
    probe = (saved & 0xFFFF1FFF) | 0x2000;
    func_00126C40(&probe);
    func_00126C50(&probe);
    func_00126C40(&saved);
    return ((probe >> 13) & 7) == 0;
}
