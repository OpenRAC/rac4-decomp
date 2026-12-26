#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_list_box_vtable[];
s32 mp_widget_construct_base();
s32 mp_list_box_init();

/* Constructs a base widget, switches it to the list box vtable and initializes it; returns the
   list. */
s64 mp_list_box_construct(char *list, s32 desc) {
    mp_widget_construct_base(list);
    *(s32 *)(list + 88) = (s32)mp_list_box_vtable;
    mp_list_box_init(list, desc);
    return (s32)list;
}
