/* cflags: -mno-split-addresses */
#include "network_string.h"
#include "names/core.h"

extern s32 libc_strlen(const char *text);

/* Returns the string's length including the terminator. */
s32 func_01EEDFE0(char *text)
{
    return libc_strlen(text) + 1;
}
