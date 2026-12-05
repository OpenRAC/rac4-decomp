/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern void func_01F04C2C();
extern s32 func_01F04E88(s32 arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern u8 *D_0016E430;
extern char D_0019C400[];

// Allocate a 0x58-byte object, register it and store it in the global's field 0x30D0, asserting that it is not null.
void func_01EEF83C(void) {
    u8 *base;
    u8 *p;
    s32 obj;
    base = D_0016E430;
    obj = func_01F04E88(0x58);
    func_01F04C2C(obj);
    *(s32 *)(base + 0x30D0) = obj;
    p = D_0016E430;
    p = *(u8 **)(p + 0x30D0);
    if (p == 0) {
        func_01F0C090(D_0019C400, 0x5DE);
    }
}
