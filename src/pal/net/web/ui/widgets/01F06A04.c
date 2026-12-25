/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct { const char *name; s8 value; } Entity;

extern const Entity D_0016E688__pal[];
extern s32 is_decimal_digit(s32);
extern long libc_strtol(const char *, char **, s32);
extern s32 libc_strncmp(const char *, const char *, u32);

/* Decode one byte, recognizing decimal references and named entities. */
s8 func_01F06A04__pal(char *text, s32 *offset)
{
    char *end;
    s32 i;
    s8 c;

    if (text[*offset] == '&') {
        if (text[*offset + 1] == '#') {
            if (is_decimal_digit(text[*offset + 2])) {
                long code = libc_strtol(text + *offset + 2, &end, 10);
                if (*end++ == ';' && code < 256) {
                    *offset = end - text;
                    return (s8)code;
                }
            }
        } else {
            for (i = 0; D_0016E688__pal[i].name; ++i) {
                const char *name = D_0016E688__pal[i].name;
                if (libc_strncmp(name, text + *offset, libc_strlen(name)) == 0) {
                    *offset += libc_strlen(name);
                    return D_0016E688__pal[i].value;
                }
            }
        }
    }
    c = text[*offset];
    ++*offset;
    return c;
}
