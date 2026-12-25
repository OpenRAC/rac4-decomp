/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern s32 func_01EEE12C(void);
extern void func_01EE6AF8(void *, s32);

// Passes the first non-empty child of the object returned by func_01EEE12C (offsets 0xA8, then 0xA4) to func_01EE6AF8.
void func_01F0C720(void *arg0, void *arg1, s32 arg2) {
    u8 *manager;
    u8 *child;
    s32 value;

    manager = (u8 *)func_01EEE12C();
    value = arg2;
    child = *(u8 **)(manager + 0xA8);
    if (child == NULL || *(s32 *)(child + 0x3A30) == 0) {
        child = *(u8 **)(manager + 0xA4);
        arg2 = 0;
        if (child == NULL || *(s32 *)(child + 0x3A30) == 0) {
            child = NULL;
        }
    }
    if (child != NULL) {
        func_01EE6AF8(child, value);
    }
}
