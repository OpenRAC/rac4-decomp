/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[4]; u16 definition_count; char _p6[2]; s32 *definitions; } FieldSchema;
typedef struct { s32 a; s32 b; } PairUs;

extern PairUs net_schema_empty_definition;

/* Returns the pair of the table's i-th entry and the given word, or a default pair when the
   table is null or i is out of range. */
PairUs net_schema_get_definition(FieldSchema *table, u16 i, s32 data) {
    PairUs r;
    if (table == 0) {
        return net_schema_empty_definition;
    }
    if (i >= table->definition_count) {
        return net_schema_empty_definition;
    }
    r.a = table->definitions[i];
    r.b = data;
    return r;
}
