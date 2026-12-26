/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct HashNode {
    void *f0;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode **buckets;
    u8 pad4[8];
    u32 bucket_count;
    u32 allocated_buckets;
    u32 split_index;
    u32 round_size;
    u8 pad1C[0x2C];
    u64 contraction_count;
    u64 contraction_resize_count;
    u8 pad58[0x48];
    u32 error_count;
} HashTable;

extern void *func_004FAD00(void *, s32, s32);

/* Merges the last bucket into its partner and halves storage between rounds. */
void lh_contract(HashTable *table)
{
    u32 lastIndex = table->split_index + table->round_size;
    HashNode **buckets = table->buckets;
    HashNode *nodes = buckets[lastIndex - 1];
    HashNode *node;

    buckets[lastIndex - 1] = NULL;
    if (table->split_index == 0) {
        HashNode **resized = func_004FAD00(table->buckets,
                                       (table->allocated_buckets >> 1) * sizeof(*buckets),
                                       table->allocated_buckets * sizeof(*buckets));
        if (resized == NULL) {
            table->error_count++;
            return;
        }
        table->contraction_resize_count++;
        table->allocated_buckets >>= 1;
        table->split_index = (table->round_size >> 1) - 1;
        table->buckets = resized;
        table->round_size >>= 1;
    } else {
        table->split_index--;
    }

    table->bucket_count--;
    table->contraction_count++;
    node = table->buckets[table->split_index];
    if (node == NULL) {
        table->buckets[table->split_index] = nodes;
    } else {
        while (node->next != NULL) {
            node = node->next;
        }
        node->next = nodes;
    }
}
