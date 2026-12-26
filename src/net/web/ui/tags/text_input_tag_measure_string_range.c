/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebRenderer WebRenderer;
typedef struct { char _p0[0x14]; void (*measure_text)(WebRenderer *, s32, char *, s32); } WebRendererMethods;
struct WebRenderer { WebRendererMethods *vt; };
typedef struct {
    char _p0[0x80];
    WebRenderer **context;
    char _p84[0x240];
    s32 font_size;
} TextInputTag;
extern void assert_fail(void *, s32);
extern void libc_memset(void *, s32, s32);
extern void libc_strncpy(char *, char *, s32);
extern s32 libc_strlen(char *);
extern char str_text_input_tag_cpp[];
/* Copies a range of the string and measures its drawn width. */
void text_input_tag_measure_string_range(TextInputTag *tag, char *text, s32 start, s32 end) {
    char buf[0x200];
    WebRenderer *drawer;
    s32 length;
    length = end - start;
    drawer = *tag->context;
    if (length >= 0x200) {
        assert_fail(str_text_input_tag_cpp, 0x202);
    }
    libc_memset(buf, 0, 0x200);
    libc_strncpy(buf, text + start, length);
    drawer->vt->measure_text(drawer, tag->font_size, buf, libc_strlen(buf));
}
