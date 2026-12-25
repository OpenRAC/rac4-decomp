#include "common.h"
#include "names/net.h"

/* Clears both string pointers of a form field. */
void ui_form_field_clear(s32 *field) {
    field[0] = 0;
    field[1] = 0;
}
