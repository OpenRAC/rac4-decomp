/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern void func_01EF4188();
extern char D_0019DC20[];

/* On the up, down, left or right input events (code 0x11, values 0 to 3), passes the widget to
   func_01EF4188 and returns whether one was consumed. */
void func_01F00D68(u8 *self, s32 context)
{
    s32 input;
    s32 s1;

    input = *(u32 *)(*(u32 *)(self + 0x80) + 4);
    if (func_01EED8A4(input, 0x11, 0) != 0
        || func_01EED8A4(input, 0x11, 1) != 0
        || func_01EED8A4(input, 0x11, 3) != 0
        || func_01EED8A4(input, 0x11, 2) != 0) {
        s1 = *(u32 *)(*(u32 *)(self + 0x80));
        if (s1 == 0) {
            assert_fail(D_0019DC20, 0x16D);
        }
        func_01EF4188(self, input, s1, *(s32 *)self, context);
    }
}
