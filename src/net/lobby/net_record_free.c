/* cflags: -O2 -G8 -malign-jumps=4 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32 *arg0);

typedef struct {
    s32 f0;
    s32 field_mask;
} RecordBlock;

/* Frees a record block that is still marked in use. Returns 0 or -21. */
s32 net_record_free(RecordBlock *block) {
    RecordBlock *p = block;
    if (p != 0 && p->field_mask != 0) {
        p->field_mask = 0;
        return dme_heap_free((s32 *)&block) ? -0x15 : 0;
    }
    return -0x15;
}
