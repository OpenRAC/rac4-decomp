/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 *ui_enum_attribute_names[];

/* Reads an attribute naming one of nine words and stores its index in *out. Returns 0 if it is
   missing or unknown. */
s32 ui_read_enum_attribute(s32 element, s32 attr_name, s32 *out)
{
    char *text = (char *)xml_node_attribute((void *)element, (const u8 *)attr_name);
    s32 i;

    if (text != 0) {
        for (i = 0; i < 9; i++) {
            if (libc_strcmp(text, (const char *)ui_enum_attribute_names[i]) == 0) {
                *out = i;
                return 1;
            }
        }
    }
    return 0;
}
