/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void *func_01EE98D8(void *arg0, s32 arg1);
extern s32 func_01EF3DF4(void *arg0);

/* Walks up to 256 entries and runs a virtual call on those that pass a check. */
void func_01EE7860(void *arg0, s32 arg1) {
    s32 i;
    void *obj;

    if (*(s32 *)((u8 *)arg0 + 0x3A30) != 0) {
        if (arg1 != 0) {
            for (i = 0; i < 0x100; i++) {
                if (func_01EE98D8(arg0, i) == 0) {
                    break;
                }
                if (func_01EF3DF4(func_01EE98D8(arg0, i)) != 0) {
                    obj = func_01EE98D8(arg0, i);
                    (*(void (**)(void *))(*(s32 *)((u8 *)obj + 0xB0) + 0x10))(obj);
                }
            }
        }
    }
}
