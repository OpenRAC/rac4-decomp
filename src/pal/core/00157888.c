#include "common.h"

typedef struct {
    u32 mask[3];
    u32 offset;
} Record;

typedef struct {
    u8 pad0[8];
    s32 active;
    u8 padC[4];
    Record records[100];
} Table;

extern Table *D_0021DDF8;
extern u8 D_01F38000[];
extern s32 func_00157738(u8 *, u32);

/* Visit records selected by the next channel and count calls. */
s32 func_00157888__pal(s32 channel)
{
    Table *table = D_0021DDF8;
    s32 count = 0;

    if (table != NULL && table->active) {
        s32 i;
        s32 word;
        u32 bit;

        channel = (s32)((u32)channel + 1);
        if ((u32)channel >= 82)
            channel = 0;
        word = channel / 32;
        bit = 1U << (channel & 31);
        for (i = 0; i < 100 && table->records[i].offset; i++) {
            if (table->records[i].mask[word] & bit) {
                func_00157738((u8 *)(table->records[i].offset + (u32)D_0021DDF8), (u32)D_01F38000);
                count++;
            }
        }
    }
    return count;
}
