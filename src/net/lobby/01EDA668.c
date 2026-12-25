/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct E_01EDA668 {
    u16 id;
    u8 pad2[0x8 - 0x2];
    s32 unk8;
    u8 padC[0x10 - 0xC];
    s32 unk10;
    s32 unk14;
} E_01EDA668;

typedef struct O_01EDA668 {
    s32 unk0;
    s16 unk4;
    s32 unk8;
    s32 unkC;
} O_01EDA668;

extern s32 dme_heap_alloc(void *, s32);

/* Builds a 16-byte field table header from a list of definitions; each must be non-null, have
   its index as id and three non-zero members. Returns null otherwise. */
O_01EDA668 *func_01EDA668(s32 context, E_01EDA668 **defs, u32 list_size) {
    O_01EDA668 *p;
    u32 n;
    u16 count;
    u16 i;
    s32 mask;
    E_01EDA668 *e;

    mask = 0;
    n = list_size >> 2;
    count = n;
    if (defs == NULL) {
        return NULL;
    }
    if (count == 0) {
        return NULL;
    }
    for (i = 0; i < count; i++) {
        e = defs[i];
        if (e == NULL) {
            return NULL;
        }
        if (e->id != i) {
            return NULL;
        }
        if (e->unk14 == 0) {
            return NULL;
        }
        if (e->unk10 == 0) {
            return NULL;
        }
        if (e->unk8 == 0) {
            return NULL;
        }
        mask |= 1 << i;
    }
    dme_heap_alloc(&p, 0x10);
    p->unk0 = context;
    p->unk8 = (s32)defs;
    p->unk4 = n;
    p->unkC = mask;
    return p;
}
