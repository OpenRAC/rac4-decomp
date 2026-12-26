/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls -fno-schedule-insns */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 ui_form_field_has_name(const void *entry, const char *name);
extern void ui_form_field_set(void *arg0, s32 arg1, s32 arg2);
extern s32 ui_form_field_is_value_empty(char *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern char ui_form_field_file_name[];

// Look through the five 8-byte slots for one that accepts the name and set it there; report a bad call or no free slot.
void ui_form_fields_set(char *slots, s32 name, s32 value) {
    s32 i;
    s32 found;

    if (name == 0 || value == 0) {
        assert_fail(ui_form_field_file_name, 0x8F);
    }
    for (i = 0; i < 5; slots += 8) {
        ui_form_field_has_name(slots, (const char *)name);
        found = ui_form_field_is_value_empty(slots);
        i++;
        if (found != 0) {
            ui_form_field_set(slots, name, value);
            return;
        }
    }
    assert_fail(ui_form_field_file_name, 0xA5);
}
