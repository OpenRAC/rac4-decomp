/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 336 / disc 332.
 *
 * Retain p5.c. SIZE ours 336 / disc 332, eight variants. Starting from the retained US loop,
 * using split addresses and moving the success exit into the loop's separate goto target
 * recovered the PAL frame and early loop body, but the compiler reserves a saved upper-address
 * register for the list and places the found block before the retry loop. The late timeout
 * branch also remains different. All 12 positional relocations in p5 are displaced, including
 * data whose PAL identities also need to be established. Observed PAL addresses are 001B2740
 * for the stream, 001B2780 for the request, 001B26C0 for the ID list, and 00169588 for the
 * selected ID. Preserve the US canonical identities D_001B26C0, D_001B2700, D_001B2640 and
 * D_00169508. The provider must cap the list at 32 IDs. PAL passes an output pointer in t0 and
 * a byte count in t1 to 01E9BE70, the reverse of the types in its tracked declaration. PAL
 * 01EAB2A0 forwards its two arguments and the status word through a tail call. The candidate
 * ignores the result, but the tracked no-argument wrapper needs reconciliation before
 * integration.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EB5C40__pal nonmatching/pal/net/func_01EB5C40.c --diff
 */
#include "net_word_pair.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Request;

extern s32 D_00169508[];
extern s32 D_001B2640[];
extern u8 D_001B26C0[];
extern Request D_001B2700[];

extern s32 func_01E9BDE0(void *, s32 *, u8 *, s32);
extern s32 func_01E9BE70(s32, Request *, s32, s32, s32 *, s32);
extern void func_01EAB2A0(void *, u32 *);
extern s32 func_01EAB360(u32);

/* Polls the listed sessions for a result or expiration of the timer. */
s32 func_01EB5C40__pal(void)
{
    s32 buf[4];
    s32 x;
    u32 pos = 0;
    s32 found = 0;
    s32 temp;
    s32 *p;
    s32 cur;
    s32 i;

    temp = func_01E9BDE0(D_001B26C0, &D_001B2700[0].f0, (u8 *)D_001B2640, 0x20);
    if (temp <= 0)
        return 0xC350;
    func_01EAB270(buf);
retry:
    i = 0;
    if (i < temp) {
        p = D_001B2640;
        do {
            cur = *p++;
            if (func_01E9BE70((s32)D_001B26C0, D_001B2700, cur, 8, &x, 4))
                return 0xC350;
            if ((x & 3) == 3)
                goto matched;
        } while (++i < temp);
    }
checked:
    if (found)
        return 0;
    func_01EAB2A0(buf, &pos);
    if (pos <= 0x17318)
        goto delay;
    return 0xC350;
matched:
    found = 1;
    D_00169508[0] = cur;
    goto checked;
delay:
    func_01EAB360(2);
    goto retry;
}
