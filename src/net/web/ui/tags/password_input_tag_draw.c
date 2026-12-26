/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 node;
    char _p4[0xB4];
    char password_text[1];
} PasswordInputTag;
extern void assert_fail(void *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_input_tag_draw_text(PasswordInputTag *, char *);
extern char str_password_input_tag_cpp[];
/* Draws a password input with one asterisk for each byte of its value. */
void password_input_tag_draw(PasswordInputTag *tag) {
    char mask[0x200];
    if (tag->node == 0) {
        assert_fail(str_password_input_tag_cpp, 0x2A);
    }
    libc_memset(mask, 0, 0x200);
    libc_memset(mask, 0x2A, libc_strlen(tag->password_text));
    text_input_tag_draw_text(tag, mask);
}
