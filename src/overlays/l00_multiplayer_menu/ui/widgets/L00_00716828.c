#include "common.h"
#include "names/level_00.h"

extern s32 func_L00_00710750();
extern s32 func_L00_007168B0(void *, s32);
extern s32 mp_text_field_vtable[];

/* Constructs a base widget, clears the edit fields, switches to the text field vtable and
   initializes it; returns the field. */
void *func_L00_00716828(u8 *field, s32 desc) {
    func_L00_00710750(field);
    field[0x160] = 0;
    *(s32 *)(field + 0x22C) = 0;
    *(s32 *)(field + 0x230) = 0;
    *(s32 *)(field + 0x234) = 0;
    *(s32 **)(field + 0x58) = mp_text_field_vtable;
    func_L00_007168B0(field, desc);
    return field;
}
