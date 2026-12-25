/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004BCED8 */

typedef struct Type1 {
    s32 f00;
    struct Type1 *f04;
    unsigned long f08;
} Type1;

typedef struct Type2 {
    Type1 **f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1C[0x38 - 0x1C];
    unsigned long f38;
    unsigned long f40;
    unsigned long f48;
    unsigned long f50;
    u8 pad58[0xA0 - 0x58];
    s32 fA0;
} Type2;

extern void *func_004FAD00(void *, s32, s32);
extern unsigned long func_00130480(unsigned long, unsigned long);

/* Splits one bucket into a new one and, when a split round completes, doubles the bucket array. */
void lh_expand(Type2 *table) {
    u32 split_index;
    Type1 **new_bucket;
    Type1 **link;
    Type1 *node;
    Type1 **new_buckets;
    u32 new_size;
    u32 i;
    unsigned long modulus;

    split_index = table->f14;
    new_bucket = &table->f00[split_index + table->f18];
    table->f0C++;
    table->f38++;
    table->f14 = split_index + 1;
    link = &table->f00[split_index];
    *new_bucket = 0;
    modulus = table->f10;
    while ((node = *link) != 0) {
        if (func_00130480(node->f08, modulus) != split_index) {
            *link = node->f04;
            node->f04 = *new_bucket;
            *new_bucket = node;
        } else {
            link = &node->f04;
        }
    }
    if (table->f14 >= table->f18) {
        new_size = table->f10 * 2;
        new_buckets = func_004FAD00(table->f00, table->f10 * 8, table->f10 * 4);
        if (new_buckets == 0) {
            table->f14 = 0;
            table->fA0++;
            return;
        }
        for (i = table->f10; i < new_size; i++) {
            new_buckets[i] = 0;
        }
        table->f00 = new_buckets;
        table->f18 = table->f10;
        table->f10 = new_size;
        table->f40++;
        table->f14 = 0;
    }
}
