#include "common.h"

extern void func_L00_00717D98(s32 a0);
extern u8 D_1EE600[];

/* Releases the join slots 1 to 3 whose pad is disconnected: removes the preview and clears the
   ready flag and choices. */
void func_L00_00747798(u8 *menu) {
    s32 *p = (s32 *)(menu + 0x268);
    u32 i = 1;
    u8 *ready = menu + 0x294;
    u8 *pads = (u8 *)D_1EE600;
    s32 stride = 0x5C0;
    do {
        s32 pad = p[0];
        if (~pad != 0 && *(s32 *)(pads + pad * stride + 0x19C) == 0) {
            func_L00_00717D98(i);
            ready[i] = 0;
            p[0] = -1;
            p[4] = 0;
            if (menu[0x299] != 0) {
                p[8] = 0;
            }
        }
        i++;
        p++;
    } while (i < 4);
}
