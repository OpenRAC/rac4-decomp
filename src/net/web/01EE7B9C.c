/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void *func_01EE98D8(void *arg0, s32 arg1);
extern void assert_fail(const char *, s32);
extern u8 D_0019B460[];

// Walks slots 0 to 0xFF of arg0; each slot that answers gets a second lookup and its vtable call (entry 0x14).
void func_01EE7B9C(void *arg0) {
    s32 i;
    void *temp_s0;

    for (i = 0; i < 0x100; i++) {
        if (func_01EE98D8(arg0, i) == NULL) {
            break;
        }
        temp_s0 = func_01EE98D8(arg0, i);
        if (temp_s0 == NULL) {
            assert_fail(D_0019B460, 0x638);
        }
        (*(void (**)(void *, void *))(*(u8 **)((u8 *)temp_s0 + 0xB0) + 0x14))(temp_s0, arg0);
    }
}
