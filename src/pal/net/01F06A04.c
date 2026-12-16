/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "core_string.h"

typedef struct { const char *name; s8 value; } Entity;

extern const Entity D_0016E688__pal[];
extern s32 func_01EEE070(s32);
extern long func_00126718(const char *, char **, s32);
extern s32 func_0011AE00(const char *, const char *, u32);

/* Decode one byte, recognizing decimal references and named entities. */
s8 func_01F06A04__pal(char *text, s32 *offset)
{
    char *end;
    s32 i;
    s8 c;

    if (text[*offset] == '&') {
        if (text[*offset + 1] == '#') {
            if (func_01EEE070(text[*offset + 2])) {
                long code = func_00126718(text + *offset + 2, &end, 10);
                if (*end++ == ';' && code < 256) {
                    *offset = end - text;
                    return (s8)code;
                }
            }
        } else {
            for (i = 0; D_0016E688__pal[i].name; ++i) {
                const char *name = D_0016E688__pal[i].name;
                if (func_0011AE00(name, text + *offset, func_0011AB04(name)) == 0) {
                    *offset += func_0011AB04(name);
                    return D_0016E688__pal[i].value;
                }
            }
        }
    }
    c = text[*offset];
    ++*offset;
    return c;
}
