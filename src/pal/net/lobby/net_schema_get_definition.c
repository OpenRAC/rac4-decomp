/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { char _p0[4]; u16 f4; char _p6[2]; s32 *f8; } Tab;
typedef struct { s32 a; s32 b; } Pair;

extern Pair net_schema_empty_definition;

/* Returns word i of the table paired with arg2, or the default pair when the table is null or i is out of range. */
Pair net_schema_get_definition(Tab *table, u16 i, s32 data) {
    Pair r;
    if (table == 0) {
        return net_schema_empty_definition;
    }
    if (i >= table->f4) {
        return net_schema_empty_definition;
    }
    r.a = table->f8[i];
    r.b = data;
    return r;
}
