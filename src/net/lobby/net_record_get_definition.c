/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[8]; s32 *definitions; } FieldSchema;
typedef struct { u16 id; char _p2[6]; } RecordEntry;
typedef struct { FieldSchema *schema; char _p4[8]; RecordEntry e[32]; } RecordBlock;
typedef struct { s32 a; s32 b; } Pair;

/* Returns the table word selected by entry i, paired with arg2. */
Pair net_record_get_definition(RecordBlock *record, u16 i, s32 data) {
    Pair r;
    Pair tmp;
    tmp.a = record->schema->definitions[record->e[i].id];
    tmp.b = data;
    r = tmp;
    return r;
}
