/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern u8 D_0019CBC0[];
extern s32 func_01EF308C(u8 *, u8 *, s32 *);
extern s32 D_0016A940;
extern u8 D_0019CBD8[];
extern s32 D_0016A944;

void func_01EF68E8(u8 **arg0) {
    s32 first;
    s32 *destination = &D_0016A940;
    s32 second;

    first = -1;
    func_01EF308C(*arg0, D_0019CBC0, &first);
    second = -1;
    if (first != -1) *destination = first;
    func_01EF308C(*arg0, D_0019CBD8, &second);
    if (second != -1) D_0016A944 = second;
}
