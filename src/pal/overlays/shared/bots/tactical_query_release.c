/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    u8 pad4[2];
    u16 step_count;
    u8 pad8[4];
    u16 tag;
} TacticalQuery;

/* Reset the fields when a record is supplied. */
s32 tactical_query_release(TacticalQuery *obj) {
    if (obj != NULL) {
        obj->step_count = 0;
        obj->tag = 0xFFFF;
        obj->f0 = 0;
        return 1;
    }
    return 1;
}
