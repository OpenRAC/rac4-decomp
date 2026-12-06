#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00595628). */
extern void func_L00_005C0E28(void);
extern s32 func_L00_005C12E8(s16 c);

void func_L00_005C14E0(void *a0, void *a1) {
    u8 *src = a0;
    u8 *dst = a1;
    s32 n = 0;
    s32 c;
    s32 r;

    func_L00_005C0E28();
    while (src[0] | src[1]) {
        c = (src[0] << 8) | src[1];
        r = func_L00_005C12E8(c);
        if (r & 0x8000) {
            dst[n++] = r >> 8;
            dst[n++] = r;
        } else {
            dst[n++] = r;
        }
        src += 2;
    }
    dst[n] = 0;
}
