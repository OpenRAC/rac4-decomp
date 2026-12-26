#include "common.h"
#include "names/levels.h"

typedef struct MpListBox MpListBox;
struct MpListBox {
    char _p0[0x10A60];
    s32 f10A60;
    s32 f10A64;
};

/* Returns whether the cursor differs from its previous position. */
s32 mp_list_box_cursor_changed(MpListBox *list) {
    return list->f10A60 != list->f10A64;
}
