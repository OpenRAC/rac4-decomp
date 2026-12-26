#include "common.h"
#include "names/levels.h"

typedef struct MpListBox MpListBox;
struct MpListBox {
    char _p0[0x10E74];
    s32 f10E74;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the first visible entry index. */
s32 mp_list_box_get_first_visible(MpListBox *list) {
    return list->f10E74;
}
