/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct { char _p0[0x14]; void (*f14)(Type1 *, s32, char *, s32); } Type2;
struct Type1 { Type2 *vt; };
typedef struct {
    char _p0[0x80];
    Type1 **f80;
    char _p84[0x240];
    s32 f2C4;
} Type3;
extern void assert_fail(void *, s32);
extern void libc_memset(void *, s32, s32);
extern void libc_strncpy(char *, char *, s32);
extern s32 libc_strlen(char *);
extern char D_0019D4A0[];
/* Copies a range of the string and measures its drawn width. */
void text_input_tag_measure_string_range(Type3 *tag, char *text, s32 start, s32 end) {
    char buf[0x200];
    Type1 *drawer;
    s32 length;
    length = end - start;
    drawer = *tag->f80;
    if (length >= 0x200) {
        assert_fail(D_0019D4A0, 0x202);
    }
    libc_memset(buf, 0, 0x200);
    libc_strncpy(buf, text + start, length);
    drawer->vt->f14(drawer, tag->f2C4, buf, libc_strlen(buf));
}
