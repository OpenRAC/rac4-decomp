/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

// Index the 0x45C table by the difference of the two 0x10A60 counters.
s32 mp_list_box_get_selected_row_element(u8 *p) {
    u8 *q;
    s32 diff;

    q = p;
    diff = *(s32 *)(q + 0x10A60) - *(s32 *)(q + 0x10E74);
    q += diff * 4;
    return *(s32 *)(q + 0x45C);
}
