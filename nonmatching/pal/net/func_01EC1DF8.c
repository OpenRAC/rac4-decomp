/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 3/468 (3 words differ).
 * First differing words at +0x58, +0x15C, +0x19C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EC1DF8 nonmatching/pal/net/func_01EC1DF8.c --diff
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

s32 func_01EC1DF8(Type2 *p, u8 *data, s32 *found) {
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
                return 0;
            }
        } else {
            if (seq > p->f68 && seq <= p->f68 + 0x7FFF)
                goto list;
            {
                *found = 1;
                return 0;
            }
        }
    list:
        node = 0;
        if ((u32)p + 0x24 != 0)
            node = p->f30;
        for (; node != 0; node = node->f4) {
            u8 *buf;
            if (node->f0 == 0)
                continue;
            buf = node->f8;
            ((u8 *)&nodeFlags)[0] = buf[0];
            ((u8 *)&nodeFlags)[1] = buf[1];
            nodeFlags &= 0xF800;
            if ((flags & 0x4000) && (nodeFlags & 0x4000) && seq == func_01EBD5C8(buf)) {
                *found = 1;
                break;
            }
        }
    } else if (flags & 0x2000) {
        if ((s16)(p->f66 - func_01EBD5C8(data)) >= 0) {
            *found = 1;
            if (p->f66 < 0x7FFF && (s16)func_01EBD5C8(data) < 0) {
                p->f66 = func_01EBD5C8(data);
                *found = 0;
            }
        }
    }
done:
    ret = 0;
out:
    return ret;
}
