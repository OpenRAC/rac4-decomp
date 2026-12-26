/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strstr(const char *, const char *);
extern s32 ui_string_table_add(s32, char *, char *);
extern const char str_svodata_break[];

/* Cuts the text at its 14-character marks into pairs, at most 64 of them, and hands each pair on. */
s32 ui_string_table_add_from_text(s32 arg0, char *text) {
    s32 count;
    char *mark;
    char *value;
    char *end;

    if (libc_strstr(text, str_svodata_break) != 0) {
        for (count = 0; count < 0x40; count++) {
            mark = libc_strstr(text, str_svodata_break);
            if (mark == 0) {
                break;
            }
            value = mark + 14;
            *mark = 0;
            end = libc_strstr(value, str_svodata_break);
            *end = 0;
            ui_string_table_add(arg0, text, value);
            text = end + 14;
        }
    }
    return 1;
}
