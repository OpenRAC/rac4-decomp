/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_svostring_cpp[];

/* Copy a source string within the destination capacity. */
char *web_strncpy(char *dst, const char *src, u32 size)
{
    u32 i = 0;
    char *out;
    const char *in;

    if (src == NULL)
        assert_fail(str_svostring_cpp, 0x44);
    if (dst == NULL)
        assert_fail(str_svostring_cpp, 0x45);
    if (size == 0)
        assert_fail(str_svostring_cpp, 0x48);

    goto test;
store:
    *out = *(const u8 *)in;
test:
    out = dst + i;
    if (i >= size) {
        out[-1] = 0;
        return dst;
    }
    in = src + i;
    i++;
    if (*in != 0)
        goto store;

    *out = 0;
    return dst;
}
