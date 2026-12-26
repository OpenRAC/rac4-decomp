#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_widget_construct_base();
extern s32 mp_text_field_init(void *, s32);
extern s32 mp_text_field_vtable[];

/* Constructs a base widget, clears the edit fields, switches to the text field vtable and
   initializes it; returns the field. */
void *mp_text_field_construct(u8 *field, s32 desc) {
    mp_widget_construct_base(field);
    field[0x160] = 0;
    *(s32 *)(field + 0x22C) = 0;
    *(s32 *)(field + 0x230) = 0;
    *(s32 *)(field + 0x234) = 0;
    *(s32 **)(field + 0x58) = mp_text_field_vtable;
    mp_text_field_init(field, desc);
    return field;
}
