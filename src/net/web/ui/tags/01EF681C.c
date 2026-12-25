/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 func_01EEE12C(void);
extern s32 web_get_heap(void);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void assert_fail(const char *, s32);
extern s32 func_01F0C194();
extern s32 D_0019CB38[];
extern s32 D_0019CBA0[];
extern s32 D_0019CBB0[];

/* Reads two attributes from the element and, when both are present, passes them to
   func_01F0C194. */
void func_01EF681C(s32 *widget) {
    s32 first;
    s32 second;
    s32 found;

    if (func_01EEE12C() == 0) {
        assert_fail((const char *)D_0019CB38, 0xB5);
    }
    first = 0;
    second = -1;
    found = func_01EF339C(*widget, D_0019CBA0, &first);
    ui_read_int_attribute(*widget, (s32)D_0019CBB0, &second);
    if (found != 0 && second != -1) {
        if (func_01EEE12C() == 0) {
            assert_fail((const char *)D_0019CB38, 0xCB);
        }
        func_01F0C194(web_get_heap(), first, second);
    }
}
