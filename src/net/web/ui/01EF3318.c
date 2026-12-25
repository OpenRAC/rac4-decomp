/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 *D_0016E4A0[];

/* Reads an attribute naming one of nine words and stores its index in *out. Returns 0 if it is
   missing or unknown. */
s32 func_01EF3318(s32 element, s32 attr_name, s32 *out)
{
    char *text = (char *)xml_node_attribute((void *)element, (const u8 *)attr_name);
    s32 i;

    if (text != 0) {
        for (i = 0; i < 9; i++) {
            if (libc_strcmp(text, (const char *)D_0016E4A0[i]) == 0) {
                *out = i;
                return 1;
            }
        }
    }
    return 0;
}
