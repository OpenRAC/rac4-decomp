/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    char _p4[0xB4];
    char fB8[1];
} Type1;
extern void assert_fail(void *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_input_tag_draw_text(Type1 *, char *);
extern char D_0019D7B0[];
/* Draws a password input with one asterisk for each byte of its value. */
void password_input_tag_draw(Type1 *tag) {
    char mask[0x200];
    if (tag->f0 == 0) {
        assert_fail(D_0019D7B0, 0x2A);
    }
    libc_memset(mask, 0, 0x200);
    libc_memset(mask, 0x2A, libc_strlen(tag->fB8));
    text_input_tag_draw_text(tag, mask);
}
