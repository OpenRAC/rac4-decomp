/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef void (*Type2)(Type1 *, s32, f32, f32, s32, char *, s32, s32, s32, s32);
typedef struct TruncatedText {
    char c[0x32];
} TruncatedText;

extern void libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);

/* Draws at most 50 characters of a string: copies it, cuts the original at 50 when longer, and
   calls the drawing interface's text method. */
void web_renderer_draw_text_truncated(Type1 *arg0, s32 arg1, f32 fa, f32 fb, s32 arg2, char *text, s32 length, s32 arg5, s32 arg6, s32 arg7) {
    char buf[0x33];
    u8 *p;

    libc_memset(buf, 0, 0x33);
    if (length >= 0x33) {
        *(TruncatedText *)buf = *(TruncatedText *)text;
        length = 0x32;
        text[0x32] = 0;
    } else {
        libc_strncpy(buf, text, length + 1);
    }
    p = *(u8 **)arg0;
    p = *(u8 **)(p + 0x10);
    ((Type2)p)(arg0, arg1, fa, fb, arg5, text, length, arg2, 0, arg7);
}
