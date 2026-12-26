/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char str_sv_padlup[];
extern s32 ui_pad_button_masks[];

/* Looks up an attribute and, if it is one of 25 known names, stores the value paired with it in
   *out and returns 1; otherwise 0. */
s32 ui_read_pad_button_attribute(s32 arg0, void *element, const u8 *attr_name, s32 *out) {
    s32 text;
    s32 i;
    char *names;
    s32 *values;

    text = xml_node_attribute(element, attr_name);
    if (text != 0) {
        i = 0;
        values = ui_pad_button_masks;
        names = str_sv_padlup;
        do {
            const char *t = names;
            names += 14;
            if (libc_strcmp((const char *)text, t) == 0) {
                *out = *values;
                return 1;
            }
            i++;
            values++;
        } while (i < 25);
    }
    return 0;
}
