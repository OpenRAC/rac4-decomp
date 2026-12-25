/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct { char _p0[0x869C]; s32 f869C; } Type1;
extern char D_0019BAB0[];
extern s32 libc_strncmp(char *, char *, s32);
extern s32 is_decimal_digit(s32);
extern s32 func_0011EB90(char *);
extern char *func_0011A700(char *, s32);

/* Parses a 7-character header line: stores the number that follows (600 when it is not one) and returns the start of the next line. */
char *func_01EEB110__pal(Type1 *o, char *s) {
    char *p;

    if (libc_strncmp(s, D_0019BAB0, 7) != 0) {
        return 0;
    }
    s += 9;
    if (is_decimal_digit(*s) == 0) {
        o->f869C = 600;
        return 0;
    }
    o->f869C = func_0011EB90(s);
    p = func_0011A700(s, 10);
    return p ? p + 1 : 0;
}
