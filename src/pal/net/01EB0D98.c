/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char pad0[0x20];
    u8 f20[0x10];
    u32 f30;
} Type1;

extern void func_0011A370(void *, void *, u32);
extern void func_01EB0EE8(Type1 *, u8 *);

/* Feeds bytes to a 16-byte block digest: completes the pending block, processes whole blocks, keeps the rest. */
void func_01EB0D98(Type1 *a0, u8 *a1, u32 a2) {
    u32 idx;
    u32 part;
    u32 i;

    idx = a0->f30;
    part = 0x10 - idx;
    a0->f30 = (idx + a2) & 0xF;
    if (a2 >= part) {
        func_0011A370(&a0->f20[idx], a1, part);
        func_01EB0EE8(a0, a0->f20);
        for (i = part; i + 0xF < a2; i += 0x10) {
            func_01EB0EE8(a0, &a1[i]);
        }
        idx = 0;
    } else {
        i = 0;
    }
    func_0011A370(&a0->f20[idx], &a1[i], a2 - i);
}
