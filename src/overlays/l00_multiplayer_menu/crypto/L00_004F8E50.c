/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Type1 {
    void *f0;
    struct Type1 *f4;
} Type1;

typedef struct {
    Type1 **f0;
    u8 pad4[8];
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1C[0x2C];
    u64 f48;
    u64 f50;
    u8 pad58[0x48];
    u32 fA0;
} Type2;

extern void *func_004FAD00(void *, s32, s32);

/* Merges the last bucket into its partner and halves storage between rounds. */
void func_L00_004F8E50(Type2 *table)
{
    u32 lastIndex = table->f14 + table->f18;
    Type1 **buckets = table->f0;
    Type1 *nodes = buckets[lastIndex - 1];
    Type1 *node;

    buckets[lastIndex - 1] = NULL;
    if (table->f14 == 0) {
        Type1 **resized = func_004FAD00(table->f0,
                                       (table->f10 >> 1) * sizeof(*buckets),
                                       table->f10 * sizeof(*buckets));
        if (resized == NULL) {
            table->fA0++;
            return;
        }
        table->f50++;
        table->f10 >>= 1;
        table->f14 = (table->f18 >> 1) - 1;
        table->f0 = resized;
        table->f18 >>= 1;
    } else {
        table->f14--;
    }

    table->fC--;
    table->f48++;
    node = table->f0[table->f14];
    if (node == NULL) {
        table->f0[table->f14] = nodes;
    } else {
        while (node->f4 != NULL) {
            node = node->f4;
        }
        node->f4 = nodes;
    }
}
