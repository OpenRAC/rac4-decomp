/* cflags: -mno-split-addresses */
#include "common.h"
extern s32 D_0021DE98;
extern u8 *D_0021DC04;
extern u8 *D_0021DC08[];
extern void *func_0011A370(void *dst, const void *src, unsigned int len);


void func_L00_007367A8(u8 *obj)
{
    *(s32 *)(obj + 0x28) = 0;
    if (D_0021DE98 == 0 && D_0021DC04 != 0) {
        obj[0x2C] = *D_0021DC08[0];
        func_0011A370(obj + 0x2D, D_0021DC04, obj[0x2C]);
    } else {
        obj[0x2C] = 8;
    }
}
