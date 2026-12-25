/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "pal/l00_record_iteration.h"
#include "names/levels.h"

typedef struct PalL00RecordNode PalL00RecordNode;
struct PalL00RecordNode {
    void *value;
    PalL00RecordNode *next;
};

struct PalL00Records {
    PalL00RecordNode **buckets;
    u8 unknown_04[8];
    s32 count;
};

/* Calls `callback` with `context` on every entry of the hash table, walking buckets from the
   last to the first. */
void lh_doall_arg(PalL00Records *table, PalL00RecordCallback callback, void *context) {
    s32 i;
    PalL00RecordNode *node;
    void *data;

    for (i = (s32)((u32)table->count - 1U); i >= 0; i--) {
        node = table->buckets[i];
        while (node) {
            data = node->value;
            node = node->next;
            callback(data, context);
        }
    }
}
