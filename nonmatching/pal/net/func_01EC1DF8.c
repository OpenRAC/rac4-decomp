/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. SIZE ours 460 / disc 468.
 * Historical compiled precursor: SIZE ours 460 / disc 468.
 *
 * This draft widens the embedded header to four bytes because the sequence helper reads
 * its last two bytes. Input headers must
 * contain four readable bytes and list nodes must stay live. The queue-head condition and
 * cursor schedule remain unresolved.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EC1DF8 nonmatching/pal/net/func_01EC1DF8.c --diff
 */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    struct Type1 *f4;
    u8 f8[4];
} Type1;

typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    Type1 *f30;
    u8 pad34[0x32];
    u16 f66;
    u16 f68;
} Type2;

extern u16 func_01EBD5C8(u8 *);

/* Checks sequence flags and marks a record already present in the send list. */
s32 func_01EC1DF8(Type2 *p, u8 *data, s32 *found)
{
    u16 flags;
    u16 nodeFlags;
    u16 seq;
    Type1 *node;
    s32 ret = 2;
    *found = 0;
    if (p == 0)
        goto out;
    ((u8 *)&flags)[0] = data[0];
    ((u8 *)&flags)[1] = data[1];
    flags &= 0xF800;
    if (p->f0 == 0)
        goto done;
    if (flags & 0x4000) {
        seq = func_01EBD5C8(data);
        if (p->f68 >= 0x7FFF) {
            if (seq <= p->f68 - 0x7FFF || seq > p->f68)
                goto list;
            {
                *found = 1;
                goto done;
            }
        } else {
            if (seq > p->f68 && seq <= p->f68 + 0x7FFF)
                goto list;
            {
                *found = 1;
                goto done;
            }
        }
list:
        node = 0;
        if ((u32)p + 0x24 != 0)
            node = p->f30;
        for (; node != 0; node = node->f4) {
            if (node->f0 == 0)
                continue;
            ((u8 *)&nodeFlags)[0] = node->f8[0];
            ((u8 *)&nodeFlags)[1] = node->f8[1];
            nodeFlags &= 0xF800;
            if ((flags & 0x4000) && (nodeFlags & 0x4000) &&
                func_01EBD5C8(node->f8) == seq) {
                *found = 1;
                break;
            }
        }
    } else if (flags & 0x2000) {
        if ((s16)(p->f66 - func_01EBD5C8(data)) >= 0) {
            *found = 1;
            if (p->f66 < 0x7FFF && (s16)func_01EBD5C8(data) < 0) {
                *found = 0;
                p->f66 = func_01EBD5C8(data);
            }
        }
    }
done:
    ret = 0;
out:
    return ret;
}
