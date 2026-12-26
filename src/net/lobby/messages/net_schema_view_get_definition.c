#include "common.h"
#include "names/net.h"

/* Returns the first word of the object, or 0 for null. */
s32 net_schema_view_get_definition(s32 *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = *arg0;
    }
    return var_v0;
}
