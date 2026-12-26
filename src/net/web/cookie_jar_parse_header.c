/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_ccookie_cpp[];
extern s32 str_cookie_2[];

extern s8 *libc_strchr(char *, s32);
extern s32 libc_strncmp(char *, char *, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 is_whitespace(s32);
extern void assert_fail(char *, s32);
extern s32 cookie_jar_set_value(char *, char *, char *);

/* Parses a header line of the form 'header: name=value;' and stores the name and value in the
   cookie store. Returns 0 if the line cannot be parsed. */
s32 cookie_jar_parse_header(char *jar, char *line) {
    char pair[0x80];
    char *cursor;
    char *end;

    if (libc_strncmp(line, (char *)str_cookie_2, 7) == 0) {
        assert_fail((char *)str_ccookie_cpp, 0xF8);
        return 0;
    }
    cursor = libc_strchr(line, 0x3A) + 1;
    while (is_whitespace(*cursor) != 0) {
        cursor++;
    }
    libc_strncpy(pair, cursor, 0x7F);
    pair[0x7E] = 0;
    cursor = libc_strchr(pair, 0x3D);
    if (cursor == 0) {
        assert_fail((char *)str_ccookie_cpp, 0x10F);
        return 0;
    }
    *cursor = 0;
    cursor++;
    end = libc_strchr(cursor, 0x3B);
    if (end == 0) {
        assert_fail((char *)str_ccookie_cpp, 0x117);
        return 0;
    }
    *end = 0;
    return cookie_jar_set_value(jar, pair, cursor);
}
