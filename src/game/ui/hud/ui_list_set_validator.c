#include "common.h"
#include "names/game.h"

extern void ui_list_select_next(void *arg0);

/* Sets the callback that validates the list's selection and runs it on the current row; when it
   returns zero, calls `ui_list_select_next`. */
void ui_list_set_validator(void *list, s32 (*validate)(s32)) {
    s32 selected;

    *(s32 (**)(s32))((u8 *)list + 0x44) = validate;
    selected = *(s32 *)((u8 *)list + 0x54);
    if ((selected >= 0) && (validate != NULL) && (validate(selected) == 0)) {
        ui_list_select_next(list);
    }
}
