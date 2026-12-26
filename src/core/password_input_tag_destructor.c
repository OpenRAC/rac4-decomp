/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiWidget UiWidget;
struct UiWidget {
    char _p0[0xB0];
    void *vtable;
};

void ui_widget_delete(void *);
extern s32 ui_widget_base_vtable[];

/* C++ destructor: points the object's vtable at offset 0xB0 back at `ui_widget_base_vtable` and, when bit 0
   of flags is set, frees the object with `ui_widget_delete`. */
void password_input_tag_destructor(UiWidget *object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    object->vtable = ui_widget_base_vtable;
    if (should_free != 0) {
        ui_widget_delete(object);
    }
}
