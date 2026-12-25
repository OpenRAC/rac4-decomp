/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 D_0019C500[];
extern s32 D_0019C538[];

extern s8 *func_0011A700(char *, s32);
extern s32 libc_strncmp(char *, char *, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 is_whitespace(s32);
extern void assert_fail(char *, s32);
extern s32 func_01EEFF4C(char *, char *, char *);

/* Parses a header line of the form 'header: name=value;' and stores the name and value in the
   cookie store. Returns 0 if the line cannot be parsed. */
s32 func_01EF0284(char *jar, char *line) {
    char pair[0x80];
    char *cursor;
    char *end;

    if (libc_strncmp(line, (char *)D_0019C538, 7) == 0) {
        assert_fail((char *)D_0019C500, 0xF8);
        return 0;
    }
    cursor = func_0011A700(line, 0x3A) + 1;
    while (is_whitespace(*cursor) != 0) {
        cursor++;
    }
    libc_strncpy(pair, cursor, 0x7F);
    pair[0x7E] = 0;
    cursor = func_0011A700(pair, 0x3D);
    if (cursor == 0) {
        assert_fail((char *)D_0019C500, 0x10F);
        return 0;
    }
    *cursor = 0;
    cursor++;
    end = func_0011A700(cursor, 0x3B);
    if (end == 0) {
        assert_fail((char *)D_0019C500, 0x117);
        return 0;
    }
    *end = 0;
    return func_01EEFF4C(jar, pair, cursor);
}
