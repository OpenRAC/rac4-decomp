/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, f4, f8, fc; s16 next_id; } FieldCursor;
// Clears three fields and marks the final field invalid.
s32 net_field_cursor_reset(FieldCursor *p) {
    s32 result = -0x15;
    if (p == NULL) return result;
    p->fc = 0; p->f4 = 0; p->f0 = 0; p->next_id = -1;
    return 0;
}
