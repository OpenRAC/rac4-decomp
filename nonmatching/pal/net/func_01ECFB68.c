/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 16/112 (7 words differ).
 * First differing words at +0x44, +0x48, +0x4C, +0x54.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01ECFB68__pal nonmatching/pal/net/func_01ECFB68.c --diff
 */
#include "common.h"

typedef struct { u32 key, value; } Entry;
typedef struct {
    u8 pad0[0x104];
    u32 f104;
    u8 pad108[0x10];
    u32 f118;
    u8 pad11C[0x48];
    Entry *f164;
} Type1;

extern Type1 *D_00167FB8;

s32 func_01ECFB68__pal(u32 *arg0, u32 *arg1)
{
    s32 result = 0x17;
    u32 key, slot, value;
    Type1 *p;
    Entry *e;

    if (arg0 == NULL) {
        return result;
    }
    if (arg1 == NULL) {
        return result;
    }
    key = arg0[0];
    if (key == 0) {
        return result;
    }
    result = 0x13;
    p = D_00167FB8;
    slot = p->f118;
    if (slot >= p->f104) {
        return result;
    }
    arg1[0] = slot;
    result = 0;
    e = (Entry *)((slot << 3) + (u32)p->f164);
    value = arg0[1];
    slot = p->f118;
    arg1[1] = 0;
    e->key = key;
    e->value = value;
    p->f118 = slot + 1;
    return result;
}
