/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[8]; s32 *definitions; } FieldSchema;
typedef struct { u16 id; char _p2[4]; u16 offset; } RecordEntry;
typedef struct { FieldSchema *schema; char _p4[8]; RecordEntry e[32]; } RecordBlock;
typedef struct { s32 a; s32 b; } Pair;


/* Returns the definition and data address of the i-th record. */
Pair net_record_get_field(RecordBlock *record, u16 i, s32 base) {
    Pair tmp = { record->schema->definitions[record->e[i].id], base + record->e[i].offset };
    return tmp;
}
