/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls -fno-gcse */
/*
 * PAL near match. Stock verdict: SIZE ours 268 / disc 264.
 * Stock positional PAL relocation audit: 1/14 references agree in both carriers.
 * Object-scoped audit with the observed addresses supplied in memory: 2/14 agree.
 * Observed address identities: D_00170DE8 -> 0x00170E68, D_0019E2D0 -> 0x0019E350, D_0019E2E0
 * -> 0x0019E360, D_0019E2F0 -> 0x0019E370.
 * The sentinel loop organization and saved-register order differ. Twelve references remain
 * displaced after supplying the four observed data identities in memory.
 * The 01F065D4 caller establishes the three-argument constructor. The global context must have
 * an initialized registry table with up to 256 valid slots, and each live slot must contain an
 * object with a name.
 * From the clone root:
 * python tools/check_func.py --version pal func_01F066D4__pal nonmatching/pal/net/func_01F066D4.c --diff
 */
#include "network_diagnostic.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern char *func_01EEDCD0(char *, char *, u32);
extern s32 func_01EEE12C(void);
extern void func_01EF382C(void *, s32, s32);
extern s32 func_01EF3E04(s32 arg0);

extern u8 D_00170DE8[];
extern u8 D_0019E2D0[];
extern u8 D_0019E2E0[];
extern u8 D_0019E2F0[];

void func_01F066D4__pal(void *object, s32 arg1, s32 options) {
    u8 *arg0 = object;
    s32 *base;
    s32 *s0;
    s32 v;
    s32 i;

    i = 0;
    func_01EF382C(arg0, arg1, options);
    *(u8 **)(arg0 + 0xB0) = D_00170DE8;
    func_01EEDCD0((char *)arg0 + 0x38, (char *)D_0019E2D0, 0x40);
    base = *(s32 **)(*(u8 **)(func_01EEE12C() + 0xA4) + 0x635C);
    s0 = (s32 *)((u8 *)base + 8);
    for (v = *s0++; v != 0; v = *s0++) {
        if (v != (s32)arg0 && func_0011A8A0((char *)func_01EF3E04(v), (char *)D_0019E2D0) == 0)
            func_01F0C090((char *)D_0019E2E0, 0x24);
        if (++i == 0x100)
            break;
    }
    v = func_01EE3A18((void *)arg1, D_0019E2F0);
    *(s32 *)(arg0 + 0x34) = v;
    if (v == 0) {
        func_01F0C090((char *)D_0019E2E0, 0x2A);
    }
}
