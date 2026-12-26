#include "common.h"
#include "names/levels.h"

typedef struct MpListBox MpListBox;
struct MpListBox {
    char _p0[0x10A60];
    s32 f10A60;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the cursor index. */
s32 mp_list_box_get_cursor(MpListBox *list) {
    return list->f10A60;
}
