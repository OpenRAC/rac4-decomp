#include "common.h"

extern s8 D_307254[];

/* Sets a context's list byte at 0x44, which turns its header image on. */
void func_004A01D8(s32 context, s8 enabled) {
    s8 *list;

    list = D_307254 + (context << 9);
    list[0x44] = enabled;
}
