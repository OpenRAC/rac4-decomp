#include "common.h"
#include "names/core.h"
#include "names/levels.h"

void func_L00_005C1428(u8 *src, u8 *dst);
void ucs2_to_utf8_mp(u8 *src, u8 *dst);
extern void func_L00_005C1428(u8 *, u8 *);
extern void ucs2_to_utf8_mp(u8 *, u8 *);
extern void libc_memset(void *, s32, s32);
extern void func_L00_005C16A8(void *, void *);

/* from rac3-decomp's func_L39_005957F0, constants adapted */
void func_L00_005C16A8(void *a0, void *a1) {
    u8 local[0x1000];
    libc_memset(local, 0, 0x1000);
    func_L00_005C1428(a0, local);
    ucs2_to_utf8_mp(local, a1);
}
