/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
extern void func_01F09BBC(void *);
extern void func_0011A518(void *, s32, s32);
extern void func_01F09FB0(void *);
/* tears down the five 8-byte slots of an object, clears it and hands it on */
void func_01F09F48(u8 *a0) {
    u8 *p = a0;
    s32 i;
    for (i = 4; i != -1; i--) {
        func_01F09BBC(p);
        p += 8;
    }
    func_0011A518(a0, 0, 0x28);
    func_01F09FB0(a0);
}
