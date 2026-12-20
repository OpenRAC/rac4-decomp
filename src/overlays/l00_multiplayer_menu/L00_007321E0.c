/* cflags: -mno-split-addresses */
#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_007367A8.c (85133d8c). */
extern s32 D_0021DE10;
extern u8 *D_0021DB84;
extern u8 *D_0021DB88[];
extern void *func_0011A370(void *dst, const void *src, u32 len);

/* Initializes the record length and copies its optional contents. */
void func_L00_007321E0(u8 *obj) {
    *(s32 *)(obj + 0x28) = 0;
    if (D_0021DE10 == 0 && D_0021DB84 != 0) {
        obj[0x2C] = *D_0021DB88[0];
        func_0011A370(obj + 0x2D, D_0021DB84, obj[0x2C]);
    } else {
        obj[0x2C] = 8;
    }
}
