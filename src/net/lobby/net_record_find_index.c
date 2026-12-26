/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; char _p2[6]; } RecordEntry;
typedef struct { s32 f0; u32 field_mask; char _p8[4]; RecordEntry e[32]; } RecordBlock;
/* Returns the position of the record with the given id, found by counting mask bits, or 0xFFFF. */
u16 net_record_find_index(RecordBlock *record, u16 id) {
    u32 x = record->field_mask & (0xFFFFFFFF >> ~id);
    u32 c;
    s32 n;
    c = (x & 0x55555555) + ((x >> 1) & 0x55555555);
    c = (c & 0x33333333) + ((c >> 2) & 0x33333333);
    c = (c & 0x0F0F0F0F) + ((c >> 4) & 0x0F0F0F0F);
    c = (c & 0x00FF00FF) + ((c >> 8) & 0x00FF00FF);
    c = (c & 0xFFFF) + (c >> 16);
    n = c - 1;
    if (n < 0) {
        n = 0;
    }
    return record->e[n].id == id ? n : 0xFFFF;
}
