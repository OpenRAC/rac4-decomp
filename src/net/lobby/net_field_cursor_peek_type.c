/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 *net_field_cursor_next_field(void *);
/* Return the second word of the returned object when present. */
s32 net_field_cursor_peek_type(void *arg) {
    s32 *p = net_field_cursor_next_field(arg);
    if (p) {
        return p[1];
    }
    return 0;
}
