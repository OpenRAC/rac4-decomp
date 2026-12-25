#include "common.h"

extern void func_004A1310(void *arg0);

/* Sets the callback that validates the list's selection and runs it on the current row; when it
   returns zero, calls func_004A1310. */
void func_004A11F0(void *list, s32 (*validate)(s32)) {
    s32 selected;

    *(s32 (**)(s32))((u8 *)list + 0x44) = validate;
    selected = *(s32 *)((u8 *)list + 0x54);
    if ((selected >= 0) && (validate != NULL) && (validate(selected) == 0)) {
        func_004A1310(list);
    }
}
