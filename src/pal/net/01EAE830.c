/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern void func_01EAD368(void *, void *, void *, void *);

/* Loads arg0 and arg3 byte-reversed into scratch buffers, mixes them with func_01EAD368 keyed by arg2, and writes the result back to arg3 byte-reversed. */
void func_01EAE830(u8 *arg0, u32 arg1, s32 arg2, u8 *arg3, u32 arg4) {
    s32 sp000[0x80];
    u8 sp200[0x200];
    u8 sp400[0x200];
    u8 sp600[0x200];
    u8 *p;
    u8 *q;
    u32 i;
    u8 *s;

    func_0011A518(sp000, 0, 0x200);
    func_0011A518(sp200, 0, 0x200);
    func_0011A518(sp400, 0, 0x200);
    func_0011A518(sp600, 0, 0x200);
    sp000[0] = arg2;
    s = arg0;
    p = sp200 + arg1;
    for (i = 0; i < arg1; i++) {
        *--p = *s++;
    }
    q = arg3;
    p = sp400 + arg4;
    for (i = 0; i < arg4; i++) {
        *--p = *q++;
    }
    func_01EAD368(sp600, sp400, sp000, sp200);
    q = arg3;
    p = sp600 + arg4;
    for (i = 0; i < arg4; i++) {
        *q++ = *--p;
    }
}
