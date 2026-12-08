/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 29/484 (24 words differ).
 *
 * Best candidate p8.c, BYTES 29/484 across 24 words. Ordered unsigned date checks, the
 * inverted self-parent arm and direct return after the recursive status update reproduce
 * branch structure and final length. Remaining differences are register assignment for the
 * current flags, divisor, quotient and intermediate states. The target uses t0 for original
 * flags, a2 for divisor and a3 for quotient, where the candidate uses a2, a3 and t0. The
 * comparison and update at +0x14C onward also allocate different temporary registers. A stock
 * form retaining the split flag lifetimes without combining guards is needed. Main-only PAL
 * body. 01EE2CE0 consumes both record pointers, and 01EE1758 sets the 16-byte count itself
 * before calling its comparison routine. The opaque caller type and the extended
 * NetControlNode layout need a shared contract, and recursion assumes the associated-record
 * chain reaches a terminal state. No relocation audit was run because there was no raw MATCH.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EE3070 nonmatching/pal/net/func_01EE3070.c --diff
 */
#include "net_control_list.h"

typedef struct {
    u8 pad00[8];
    NetControlNode *f8;
    u8 pad0C[8];
    u32 f14;
    u8 pad18[0x10];
    u32 f28;
    u8 pad2C[0xC];
    u32 f38;
    u32 f3C;
    u8 pad40[0x28];
    s32 f68[4];
    u8 pad78[0x40];
    s32 fB8[4];
} Type1;

extern s32 func_01EE1758(s32 *a, s32 *b);
extern s32 func_01EE2CE0(u8 *a, u8 *b);

/* Updates the record status from its date and associated record. */
s32 func_01EE3070(void *node)
{
    Type1 *arg0 = (Type1 *)node;
    u32 flags;
    u32 quot;
    u32 parentFlags;
    u32 date[2];
    NetControlNode *parent;
    s32 *key;

    if (arg0 == NULL)
        return 0x200;
    flags = arg0->f14;
    if ((flags & 4) != 0)
        return flags;
    if (arg0->f28 != 0) {
        quot = arg0->f28 / 86400U;
        date[1] = quot + 0x253D8B;
        date[0] = arg0->f28 - quot * 86400U + 43200U;
        if (date[0] >= 86400U) {
            date[1] = quot + 0x253D8C;
            date[0] -= 86400U;
        }
        if (date[1] < arg0->f3C)
            goto associate;
        if (date[1] > arg0->f3C || date[0] >= arg0->f38)
            arg0->f14 = flags | 0x100;
    }

associate:
    if (arg0->f8 == NULL) {
        key = arg0->fB8;
        if (func_01EE1758(arg0->f68, key) == 0) {
            arg0->f14 |= 0x40;
            parent = node;
        } else {
            arg0->f14 &= ~0x40U;
            parent = func_01EE1770(key);
        }
        arg0->f8 = parent;
        if (parent == NULL || func_01EE2CE0((u8 *)arg0, (u8 *)parent) != 0)
            goto unavailable;
        if ((arg0->f14 & 0x40) != 0) {
            flags = (arg0->f14 & ~0x18U) | 4;
            arg0->f14 = flags;
            if ((flags & 0x80) != 0)
                arg0->f14 = flags | 0x10;
        } else {
            arg0->f14 |= 0x18;
        }
        goto check;
unavailable:
        arg0->f14 = (arg0->f14 & ~0x18U) | 0xC;
    }

check:
    flags = arg0->f14;
    if ((flags & 0x18) == 0x18) {
        if ((flags & 0x40) != 0)
            return flags;
        parentFlags = func_01EE3070(arg0->f8);
        if ((parentFlags & 0x18) != 0x18)
            arg0->f14 = (arg0->f14 & ~0x18U) | (parentFlags & 0x118) | 4;
        return arg0->f14;
    }
    return flags;
}
