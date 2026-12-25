#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_005015B0(s32, s32);
s32 gui_element_type = 1;

/* Type check of the base element: returns 1 for the base element type id, else defers to the
   root object's check. */
s32 gui_element_is_type(s32 element, s32 type_id) {
    s32 result;
    if (gui_element_type != type_id) {
        result = func_005015B0(element, type_id);
    } else {
        result = 1;
    }
    return result;
}
