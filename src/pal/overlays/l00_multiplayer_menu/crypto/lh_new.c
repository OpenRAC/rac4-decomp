/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 libc_strcmp(s32, s32);
extern u64 lh_string_hash(s32);

HashTable *lh_new(HashFunction hash, HashCompare compare)
{
    HashTable *table;
    s32 i;

    table = crypto_malloc(sizeof(*table));
    if (table != NULL) {
        table->buckets = crypto_malloc(16 * sizeof(*table->buckets));
        if (table->buckets != NULL) {
            i = 0;
            do {
                table->buckets[i++] = NULL;
            } while (i < 16);

            table->compare = compare != NULL ? compare : libc_strcmp;
            table->hash = hash != NULL ? hash : lh_string_hash;
            table->slotCount = 8;
            table->size = 16;
            table->altSize = 8;
            table->upperLoad = 512;
            table->lowerLoad = 256;
            table->minIndex = 0;
            table->itemCount = 0;
            table->splits = 0;
            table->grows = 0;
            table->merges = 0;
            table->shrinks = 0;
            table->lookups = 0;
            table->compares = 0;
            table->inserted = 0;
            table->replaced = 0;
            table->removed = 0;
            table->removeMisses = 0;
            table->hits = 0;
            table->misses = 0;
            table->probes = 0;
            table->allocationFailures = 0;
            return table;
        }
        crypto_free(table);
    }
    return NULL;
}
