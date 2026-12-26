#include "common.h"
#include "names/net.h"

/* Returns the word at offset 4 of a schema, which is sent as the field mask, or 0 when there is none. */
s32 net_schema_get_id_mask(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = *(s32 *)((u8 *)arg0 + 4);
    }
    return var_v0;
}
