/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { const char *name; s8 value; } Entity;

extern const Entity html_entity_table[];
extern s32 is_decimal_digit(s32);
extern long libc_strtol(const char *, char **, s32);
extern s32 libc_strncmp(const char *, const char *, u32);

/* Decode one byte, recognizing decimal references and named entities. */
s8 html_decode_character(char *text, s32 *offset)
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
            for (i = 0; html_entity_table[i].name; ++i) {
                const char *name = html_entity_table[i].name;
                if (libc_strncmp(name, text + *offset, libc_strlen(name)) == 0) {
                    *offset += libc_strlen(name);
                    return html_entity_table[i].value;
                }
            }
        }
    }
    c = text[*offset];
    ++*offset;
    return c;
}
