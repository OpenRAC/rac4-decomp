/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct RowSlot RowSlot;
typedef struct FallbackSlot FallbackSlot;

struct RowSlot {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
};

struct FallbackSlot {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20 - 8];
};

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0xB4 - 0x14];
    s32 fB4;
    u8 padB8[0xBC - 0xB8];
    s32 fBC;
    u8 padC0[0xCC - 0xC0];
    RowSlot **fCC;
    FallbackSlot *fD0;
    u8 padD4[0xE4 - 0xD4];
    s32 fE4;
    s32 fE8;
} SlotTable;

/* Look for an occupied slot in the rows, then the fallback array. */
s32 func_01F01F00__pal(SlotTable *a)
{
    s32 i;
    s32 j;
    s32 off;
    s32 k;
    RowSlot *e;

    for (i = 0; i < a->fBC; i++) {
        j = 0;
        if (j < a->fB4) {
            off = 0;
            do {
                e = (RowSlot *)((u32)off + (u32)a->fCC[i]);
                if (e->f4 != 0) {
                    a->fE4 = i;
                    a->fE8 = j;
                    return (a->f10 = 1);
                }
                off += sizeof(RowSlot);
            } while (++j < a->fB4);
        }
    }
    for (k = 0; k < a->fB4; k++) {
        if (a->fD0[k].f4 != 0) {
            a->fE4 = -1;
            a->fE8 = k;
            return (a->f10 = 1);
        }
    }
    a->f10 = 0;
    return 0;
}
