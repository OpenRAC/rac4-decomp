#include "common.h"

extern void func_0049C4B0(s32, s32, s32, s32);
extern void func_0049D398(s32, s32, s32);
extern u8 D_307254[];

/* Closes a context's list if it is open, clearing the selection and detaching its window and
   box. */
void func_0049F478(s32 context) {
    s32 element_id;
    u8 *list;

    list = D_307254 + (context << 9);
    if (list[0x24] != 0) {
        list[0x24] = 0;
        *(s32 *)(list + 0x2C) = -1;
        element_id = (context << 6) + 0x140002;
        func_0049D398(context, 0, element_id);
        func_0049C4B0(context, 0, element_id, 0);
    }
}
