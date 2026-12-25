/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void ui_read_int_attribute(s32, void *, s32 *);
extern void func_01EF587C(s32);
extern u8 D_0019CBF0[];
/* Reads an optional integer attribute from the element and stores it with func_01EF587C. */
void func_01EF697C(s32 *widget) {
    s32 value = -1;
    ui_read_int_attribute(*widget, D_0019CBF0, &value);
    if (value != -1) {
        func_01EF587C(value);
    }
}
