/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004BCED8 */

typedef struct HashNode {
    s32 f00;
    struct HashNode *f04;
    unsigned long f08;
} HashNode;

typedef struct HashTable {
    HashNode **buckets;
    s32 f04;
    s32 f08;
    s32 f0C;
    u32 bucket_count;
    u32 split_index;
    u32 split_round_size;
    u8 pad1C[0x38 - 0x1C];
    unsigned long f38;
    unsigned long f40;
    unsigned long f48;
    unsigned long f50;
    u8 pad58[0xA0 - 0x58];
    s32 fA0;
} HashTable;

extern void *func_004FAD00(void *, s32, s32);
extern unsigned long func_00130480(unsigned long, unsigned long);

/* Splits one bucket into a new one and, when a split round completes, doubles the bucket array. */
void lh_expand(HashTable *table) {
    u32 split_index;
    HashNode **new_bucket;
    HashNode **link;
    HashNode *node;
    HashNode **new_buckets;
    u32 new_size;
    u32 i;
    unsigned long modulus;

    split_index = table->split_index;
    new_bucket = &table->buckets[split_index + table->split_round_size];
    table->f0C++;
    table->f38++;
    table->split_index = split_index + 1;
    link = &table->buckets[split_index];
    *new_bucket = 0;
    modulus = table->bucket_count;
    while ((node = *link) != 0) {
        if (func_00130480(node->f08, modulus) != split_index) {
            *link = node->f04;
            node->f04 = *new_bucket;
            *new_bucket = node;
        } else {
            link = &node->f04;
        }
    }
    if (table->split_index >= table->split_round_size) {
        new_size = table->bucket_count * 2;
        new_buckets = func_004FAD00(table->buckets, table->bucket_count * 8, table->bucket_count * 4);
        if (new_buckets == 0) {
            table->split_index = 0;
            table->fA0++;
            return;
        }
        for (i = table->bucket_count; i < new_size; i++) {
            new_buckets[i] = 0;
        }
        table->buckets = new_buckets;
        table->split_round_size = table->bucket_count;
        table->bucket_count = new_size;
        table->f40++;
        table->split_index = 0;
    }
}
