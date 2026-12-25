/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

extern u8 D_0019CC40[];
extern s32 ui_read_int_attribute(u8 *, u8 *, s32 *);
extern s32 D_0016A9C0;
extern u8 D_0019CC58[];
extern s32 D_0016A9C4;

/* Reads two optional integer attributes from the element into globals. */
void func_01EF68E8__pal(u8 **widget) {
    s32 first;
    s32 *destination = &D_0016A9C0;
    s32 second;

    first = -1;
    ui_read_int_attribute(*widget, D_0019CC40, &first);
    second = -1;
    if (first != -1) *destination = first;
    ui_read_int_attribute(*widget, D_0019CC58, &second);
    if (second != -1) D_0016A9C4 = second;
}
