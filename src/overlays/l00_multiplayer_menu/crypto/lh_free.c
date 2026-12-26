/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);
typedef struct HashNode HashNode;
struct HashNode { s32 f0; HashNode *next; };
typedef struct { HashNode **buckets; s32 f4,f8; u32 bucket_count; } HashTable;
/* Releases chained entries, the table, and its owner. */
void lh_free(HashTable *p) {
    u32 i;
    for (i=0; i<p->bucket_count; i++) {
        HashNode *item=p->buckets[i];
        while (item) {
            HashNode *next=item->next;
            crypto_free(item);
            item=next;
        }
    }
    crypto_free(p->buckets);
    crypto_free(p);
}
