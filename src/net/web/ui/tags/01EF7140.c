/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char D_0019CCF8[];
extern s32 D_0019CE58[];

/* Looks up an attribute and, if it is one of 25 known names, stores the value paired with it in
   *out and returns 1; otherwise 0. */
s32 func_01EF7140(s32 arg0, void *element, const u8 *attr_name, s32 *out) {
    s32 text;
    s32 i;
    char *names;
    s32 *values;

    text = xml_node_attribute(element, attr_name);
    if (text != 0) {
        i = 0;
        values = D_0019CE58;
        names = D_0019CCF8;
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
