/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019CBC0[];
extern s32 ui_read_int_attribute(u8 *, u8 *, s32 *);
extern s32 D_0016A940;
extern u8 D_0019CBD8[];
extern s32 D_0016A944;

/* Reads two optional integer attributes from the element into globals. */
void func_01EF68E8(u8 **widget) {
    s32 first;
    s32 *destination = &D_0016A940;
    s32 second;

    first = -1;
    ui_read_int_attribute(*widget, D_0019CBC0, &first);
    second = -1;
    if (first != -1) *destination = first;
    ui_read_int_attribute(*widget, D_0019CBD8, &second);
    if (second != -1) D_0016A944 = second;
}
