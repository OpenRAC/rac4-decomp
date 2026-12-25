#include "common.h"
#include "names/level_00.h"

extern u8 mp_list_box_vtable[];
s32 func_L00_00710750();
s32 func_L00_007134B8();

/* Constructs a base widget, switches it to the list box vtable and initializes it; returns the
   list. */
s64 func_L00_00713440(char *list, s32 desc) {
    func_L00_00710750(list);
    *(s32 *)(list + 88) = (s32)mp_list_box_vtable;
    func_L00_007134B8(list, desc);
    return (s32)list;
}
