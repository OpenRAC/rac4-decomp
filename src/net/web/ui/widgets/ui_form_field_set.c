/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FormField FormField;
struct FormField {
    s32 name;
    s32 value;
};

u32 libc_strlen(s32);
void web_set_error(s32);
void web_copy_string(s32, s32, s32);
void assert_fail(void *, s32);
extern s32 ui_form_field_file_name;

/* Copies a name (under 0x20 characters) and a value (up to 0x100) into a form field; longer ones
   raise error 0x1E and assert. */
void ui_form_field_set(FormField *field, s32 name, s32 value) {
    if ((field->name == 0) || (field->value == 0)) {
        assert_fail(&ui_form_field_file_name, 0x3D);
    }
    if ((libc_strlen(name) >= 0x20U) || (libc_strlen(value) >= 0x101U)) {
        web_set_error(0x1E);
        assert_fail(&ui_form_field_file_name, 0x44);
    }
    if ((name == 0) || (value == 0)) {
        assert_fail(&ui_form_field_file_name, 0x48);
    }
    web_copy_string(field->name, name, libc_strlen(name) + 1);
    web_copy_string(field->value, value, libc_strlen(value) + 1);
}
