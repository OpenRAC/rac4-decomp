/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. BYTES 55/112 (24 words differ).
 *
 * Uses the canonical D_00167F38 binding and an eight-byte entry. The prologue output move,
 * context allocation, key-test branch slot and store order still differ. The caller and
 * context must supply two readable input words, two writable output words, and a table sized
 * for the recorded capacity.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01ECFB68__pal nonmatching/pal/net/func_01ECFB68.c --diff
 */
#include "net_transfer_record.h"

typedef struct Slot { u32 key; u32 value; } Slot;

typedef struct {
    u8 pad0[0x104];
    u32 f104;
    u8 pad108[0x10];
    u32 f118;
    u8 pad11C[0x48];
    struct Slot *f164;
} TableContext;



s32 func_01ECFB68__pal(u32 *arg0, u32 *arg1)
{
    s32 result = 0x17;
    u32 key, slot;
    TableContext *p;
    Slot *e;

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
    p = (TableContext *)D_00167F38;
    slot = p->f118;
    if (slot >= p->f104) {
        return result;
    }
    arg1[0] = slot;
    result = 0;
    e = &p->f164[slot];
    arg1[1] = 0;
    e->value = arg0[1];
    e->key = key;
    p->f118 = p->f118 + 1;
    return result;
}
