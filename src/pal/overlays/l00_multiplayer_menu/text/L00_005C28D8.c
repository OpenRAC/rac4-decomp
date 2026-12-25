#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

void utf8_to_ucs2_mp(u8 *src, u8 *dst);
void ucs2_to_charset_mp(u8 *src, u8 *dst);
extern void utf8_to_ucs2_mp(u8 *, u8 *);
extern void ucs2_to_charset_mp(u8 *, u8 *);
extern void libc_memset(void *, s32, s32);
extern void func_L00_005C28D8(void *, void *);

/* PAL: from rac3-decomp's func_L39_005957F0, constants adapted */
void func_L00_005C28D8(void *a0, void *a1) {
    u8 local[0x1000];
    libc_memset(local, 0, 0x1000);
    utf8_to_ucs2_mp(a0, local);
    ucs2_to_charset_mp(local, a1);
}
