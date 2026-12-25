/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void func_01F04C2C();
extern s32 func_01F04E88(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 *web_manager;
extern char D_0019C400[];

// Allocate a 0x58-byte object, register it and store it in the global's field 0x30D0, asserting that it is not null.
void func_01EEF83C(void) {
    u8 *base;
    u8 *p;
    s32 obj;
    base = web_manager;
    obj = func_01F04E88(0x58);
    func_01F04C2C(obj);
    *(s32 *)(base + 0x30D0) = obj;
    p = web_manager;
    p = *(u8 **)(p + 0x30D0);
    if (p == 0) {
        assert_fail(D_0019C400, 0x5DE);
    }
}
