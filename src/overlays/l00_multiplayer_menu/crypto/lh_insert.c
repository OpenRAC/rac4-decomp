/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct HashNode {
    void *item;
    struct HashNode *next;
    u64 hash;
} HashNode;

typedef struct {
    u8 pad0[0xC];
    u32 bucket_count;
    u8 pad10[0x10];
    u64 expand_load;
    u8 pad28[8];
    u64 item_count;
    u8 pad38[0x30];
    u64 insert_count;
    u64 replace_count;
    u8 pad78[0x28];
    u32 error_count;
} HashTable;

extern u64 func_0012FEB0(u64, u64);
extern void lh_expand(HashTable *);
extern HashNode **lh_find_slot(HashTable *, s32, u64 *);
extern void *crypto_malloc(s32);

/* Inserts a key or replaces an existing key and returns the previous value. */
void *lh_insert(HashTable *table, void *key)
{
    HashNode **link;
    HashNode *node;
    u64 hash;
    void *previous;

    table->error_count = 0;
    if (func_0012FEB0(table->item_count << 8, table->bucket_count) >= table->expand_load) {
        lh_expand(table);
    }

    link = lh_find_slot(table, (s32)key, &hash);
    node = *link;
    if (node == NULL) {
        HashNode *newNode = crypto_malloc(sizeof(*newNode));

        if (newNode == NULL) {
            table->error_count++;
            return NULL;
        }
        previous = NULL;
        newNode->item = key;
        newNode->next = NULL;
        newNode->hash = hash;
        *link = newNode;
        table->insert_count++;
        table->item_count++;
    } else {
        previous = node->item;
        node->item = key;
        table->replace_count++;
    }
    return previous;
}
