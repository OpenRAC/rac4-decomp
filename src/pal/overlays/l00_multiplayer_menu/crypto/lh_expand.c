/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"


extern u64 func_00130480(u64 value, u64 modulus);

/* Splits one bucket into a new one and, when a split round completes, doubles the bucket array. */
void lh_expand(HashTable *table) {
    u32 split = table->minIndex;
    HashNode **newBucket = &table->buckets[split + table->altSize];
    HashNode **oldBucket;
    HashNode *node;
    u64 size;

    table->slotCount++;
    table->splits++;
    table->minIndex = split + 1;
    oldBucket = &table->buckets[split];
    *newBucket = NULL;

    size = table->size;
    node = *oldBucket;
    if (node != NULL) {
        do {
            if (func_00130480(node->hash, size) != split) {
                *oldBucket = node->next;
                node->next = *newBucket;
                *newBucket = node;
            } else {
                oldBucket = &node->next;
            }
            node = *oldBucket;
        } while (node != NULL);
    }

    if (table->minIndex >= table->altSize) {
        u32 newSize = table->size * 2;
        HashNode **buckets = func_L00_004FB200(table->buckets, newSize * sizeof(*buckets), table->size * sizeof(*buckets));
        if (buckets == NULL) {
            table->minIndex = 0;
            table->allocationFailures++;
        } else {
            u32 i = table->size;
            if (i < newSize) {
                HashNode **p = (HashNode **)(i * sizeof(*p) + (u32)buckets);
                do {
                    *p = NULL;
                    i++;
                    p++;
                } while (i < newSize);
            }
            table->buckets = buckets;
            table->altSize = table->size;
            table->size = newSize;
            table->grows++;
            table->minIndex = 0;
        }
    }
}

/* Merge the last active bucket into its partner, halving storage between rounds. */
void func_L00_004F9350(HashTable *t) {
    u32 lastIndex = t->minIndex + t->altSize;
    HashNode **buckets = t->buckets;
    HashNode *nodes = buckets[lastIndex - 1];
    HashNode *node;

    buckets[lastIndex - 1] = NULL;
    if (t->minIndex == 0) {
        HashNode **resized = func_L00_004FB200(t->buckets, (t->size >> 1) * sizeof(*buckets), t->size * sizeof(*buckets));
        if (resized == NULL) {
            t->allocationFailures++;
            return;
        }
        t->shrinks++;
        t->size >>= 1;
        t->minIndex = (t->altSize >> 1) - 1;
        t->buckets = resized;
        t->altSize >>= 1;
    } else {
        t->minIndex--;
    }

    t->slotCount--;
    t->merges++;
    node = t->buckets[t->minIndex];
    if (node == NULL) {
        t->buckets[t->minIndex] = nodes;
    } else {
        while (node->next != NULL) {
            node = node->next;
        }
        node->next = nodes;
    }
}
