#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0015DB88(int *arg0, int arg1);
extern u8 ui_widget_vtable[];

/* Destroys a base element: restores the base method table and frees the memory when bit 0 of the
   flags is set. */
void gui_element_destroy(int *element, int destroy_flags) {
    int temp_a1;

    temp_a1 = destroy_flags & 1;
    *(u8 **)((u8 *)element + 0x8) = ui_widget_vtable;
    if (temp_a1 != 0) {
        func_0015DB88(element, temp_a1);
    }
}
