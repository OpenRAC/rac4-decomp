/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

void ui_form_field_alloc(s32);
void ui_form_field_wipe(s32);

/* Allocates and zeroes five consecutive form fields. */
void ui_form_fields_init(s32 arg0) {
    s32 temp_a0;
    s32 var_a0;
    s32 field;
    s32 i;

    field = arg0;
    i = 4;
    var_a0 = field;
    do {
        i -= 1;
        ui_form_field_alloc(var_a0);
        temp_a0 = field;
        field += 8;
        ui_form_field_wipe(temp_a0);
        var_a0 = field;
    } while (i >= 0);
}
