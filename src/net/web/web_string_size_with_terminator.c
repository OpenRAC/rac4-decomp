/* cflags: -mno-split-addresses */
#include "network_string.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(const char *text);

/* Returns the string's length including the terminator. */
s32 web_string_size_with_terminator(char *text)
{
    return libc_strlen(text) + 1;
}
