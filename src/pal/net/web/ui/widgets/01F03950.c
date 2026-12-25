/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern u32 libc_strlen(const char *);
extern char D_0019DF78[];

/* Copy the property text if it fits the destination, otherwise log the error. */
void func_01F03950__pal(void *owner, s32 value)
{
    char *text = (char *)value;

    if (libc_strlen(text) < 0x100) {
        web_copy_string((char *)owner + 0xB4, text, 0x100);
    } else {
        do {
            assert_fail(D_0019DF78, 0x5A);
        } while (0);
    }
}
