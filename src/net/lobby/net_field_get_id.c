/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* Returns the id of the field's definition, or 0 for null. */
u16 net_field_get_id(u16 **field)
{
    u16 *p;

    if (field == NULL) {
        return 0;
    }
    p = *field;
    return *p;
}
