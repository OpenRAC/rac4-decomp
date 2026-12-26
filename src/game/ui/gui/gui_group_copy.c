/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct GuiElement GuiElement;
typedef struct GuiElementVtable GuiElementVtable;
struct GuiElementVtable {
    char _p0[0x14];
    s32 (*is_type)();
};
struct GuiElement {
    char _p0[0x8];
    GuiElementVtable *vtable;
};

s32 ui_widget_copy(s32, void *);
s32 gui_element_copy(s32, void *);
s32 func_0050D2C8(s32, void *, s32);

/* Copies a group from the second argument to the first when the source is a group (type id 8
   check): base fields and then the block from +0x40. Always returns 0. */
s32 gui_group_copy(s32 destination, GuiElement *source) {
    if (source->vtable->is_type(source, 8) != 0) {
        gui_element_copy(destination, source);
        ui_widget_copy(destination, source);
        func_0050D2C8(destination + 0x40, (void *)((char *)source + 0x40), 0x1C8);
    }
    return 0;
}
