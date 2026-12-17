/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern u8 D_0019CC40[];
extern s32 func_01EF308C(u8 *, u8 *, s32 *);
extern s32 D_0016A9C0;
extern u8 D_0019CC58[];
extern s32 D_0016A9C4;

void func_01EF68E8__pal(u8 **arg0) {
    s32 first;
    s32 *destination = &D_0016A9C0;
    s32 second;

    first = -1;
    func_01EF308C(*arg0, D_0019CC40, &first);
    second = -1;
    if (first != -1) *destination = first;
    func_01EF308C(*arg0, D_0019CC58, &second);
    if (second != -1) D_0016A9C4 = second;
}
