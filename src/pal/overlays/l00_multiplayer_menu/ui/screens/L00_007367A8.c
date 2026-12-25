/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"
extern s32 current_level;
extern u8 *D_0021DC04;
extern u8 *D_0021DC08[];
extern void *libc_memcpy(void *dst, const void *src, unsigned int len);


void func_L00_007367A8(u8 *obj)
{
    *(s32 *)(obj + 0x28) = 0;
    if (current_level == 0 && D_0021DC04 != 0) {
        obj[0x2C] = *D_0021DC08[0];
        libc_memcpy(obj + 0x2D, D_0021DC04, obj[0x2C]);
    } else {
        obj[0x2C] = 8;
    }
}
