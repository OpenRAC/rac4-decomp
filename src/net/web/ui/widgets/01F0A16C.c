/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *func_01F09C6C(RegistryEntry *);
extern void ui_form_field_wipe(RegistryEntry *);
extern s32 libc_strlen(const char *);
extern void web_copy_string(char *, const char *, s32);
extern char ui_form_field_file_name[];

/* Returns an entry's text; one without a text is reported. */
const char *ui_form_field_get_value(const RegistryEntry *entry) {
    if (entry->value == NULL) {
        assert_fail(ui_form_field_file_name, 0x2A);
    }
    return entry->value;
}

/* Copies the two strings of the first non-empty of five entries into the caller's buffers, then releases it. */
void func_01F0A16C(RegistryEntry *entries, char *first, s32 first_size, char *second, s32 second_size) {
    s32 i;
    s32 found = 0;
    RegistryEntry *entry;
    const char *text;

    for (i = 0; i < 5; i++) {
        if (libc_strlen(ui_form_field_get_value(&entries[i])) == 0) {
            continue;
        }
        found = i;
        break;
    }
    entry = &entries[found];
    text = ui_form_field_get_value(entry);
    if (libc_strlen(text) > first_size) {
        assert_fail(ui_form_field_file_name, 0xD5);
    }
    web_copy_string(first, text, first_size);
    text = func_01F09C6C(entry);
    if (libc_strlen(text) > second_size) {
        assert_fail(ui_form_field_file_name, 0xDC);
    }
    web_copy_string(second, text, second_size);
    ui_form_field_wipe(entry);
}
