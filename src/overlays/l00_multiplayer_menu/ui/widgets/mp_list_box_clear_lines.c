#include "common.h"
#include "names/levels.h"

typedef struct MpListBox MpListBox;
typedef struct MpWidgetVtable MpWidgetVtable;
struct MpWidgetVtable {
    char _p0[0x80];
    s32 (*f80)();
};
struct MpListBox {
    char _p0[0x58];
    MpWidgetVtable *vtable;
};


/* Calls the vtable method at +0x80 with two zero arguments. */
void mp_list_box_clear_lines(MpListBox *arg0) {
    arg0->vtable->f80(arg0, 0, 0);
}
