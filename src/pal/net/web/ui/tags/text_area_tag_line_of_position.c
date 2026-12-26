/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Type2 Type2;
struct Type2 {
    s16 f0;
    s16 f2;
    u16 f4;
    u8 pad6[0x6];
};

typedef struct Type1 Type1;
struct Type1 {
    u8 pad0[0xBC];
    s32 fBC;
    u8 padC0[0x58];
    Type2 *f118;
};

extern void assert_fail(char *arg0, s32 arg1);
extern char str_text_area_tag_cpp_pal[];

/* Finds the range entry holding pos and returns its index field, clamped to the entry count. */
s32 text_area_tag_line_of_position(Type1 *arg0, s32 arg1, s32 pos) {
    s32 i;

    for (i = 0; i < arg0->fBC; i++) {
        if (arg0->f118[i].f0 <= pos && pos <= arg0->f118[i].f2) {
            if (arg0->f118[i].f4 > arg0->fBC - 1) {
                arg0->f118[i].f4 = arg0->fBC - 1;
            }
            return arg0->f118[i].f4;
        }
    }
    assert_fail(str_text_area_tag_cpp_pal, 0x742);
    return 0;
}
