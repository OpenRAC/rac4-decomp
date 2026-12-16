/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"

extern u32 func_0011AB04(const char *);
extern char D_0019DF78[];

/* Copy the property text if it fits the destination, otherwise log the error. */
void func_01F03950__pal(void *owner, s32 value)
{
    char *text = (char *)value;

    if (func_0011AB04(text) < 0x100) {
        func_01EEDCD0((char *)owner + 0xB4, text, 0x100);
    } else {
        do {
            func_01F0C090(D_0019DF78, 0x5A);
        } while (0);
    }
}
