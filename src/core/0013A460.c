/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12DFA0.c (func_0012DFA0). */
typedef struct Pkt_12DFA0 {
    s32 n0;
    s32 n1;
    u8 *d0;
    u8 *d1;
    u8 a0[0x40];
    u8 a1[0x40];
} Pkt_12DFA0;
extern s32 D_00167C00;

void func_0013A460(u32 p) {
    extern void func_00126BD0(s32);
    Pkt_12DFA0 *q = (Pkt_12DFA0 *)(p | 0x20000000);
    u8 *d;
    u8 *da;
    s32 i;

    if (q->n0 != 0) {
        d = q->d0;
        da = (u8 *)((u32)d | 0x20000000);
        for (i = 0; i < q->n0; i++) {
            u8 c = q->a0[i];
            *d++ = c;
            *da++ = c;
        }
    }
    if (q->n1 != 0) {
        d = q->d1;
        da = (u8 *)((u32)d | 0x20000000);
        for (i = 0; i < q->n1; i++) {
            u8 c = q->a1[i];
            *d++ = c;
            *da++ = c;
        }
    }
    func_00126BD0(D_00167C00);
}
