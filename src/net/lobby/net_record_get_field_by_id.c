/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u16 id; char _p2[6]; } RecordEntry;
typedef struct { s32 f0; u32 field_mask; char _p8[4]; RecordEntry e[32]; } RecordBlock;
typedef struct { s32 a; s32 b; } Pair;

extern u16 net_record_find_index(RecordBlock *m, u16 id);
extern Pair net_record_get_field(RecordBlock *m, u16 i, s32 a2);
extern Pair net_schema_empty_definition;

/* Looks up the entry of id in the map and returns its pair with arg2, or the default pair. */
Pair net_record_get_field_by_id(RecordBlock *m, u16 id, s32 a2) {
    u16 i;

    if (m == 0 || a2 == 0) {
        return net_schema_empty_definition;
    }
    i = net_record_find_index(m, id);
    if (i != 0xFFFF) {
        return net_record_get_field(m, i, a2);
    }
    return net_schema_empty_definition;
}
