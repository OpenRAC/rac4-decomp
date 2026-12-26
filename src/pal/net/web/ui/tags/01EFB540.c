/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x80];
    s32 *f80;
} TextAreaTag;

extern f32 text_area_tag_measure_range(u8 *a0, s32 a1, u8 *a2, s32 a3, s32 a4);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_text_area_tag_cpp_pal[];

/* Steps the end index back until the measured chunk fits under the limit; returns that index. */
s32 func_01EFB540__pal(TextAreaTag *o, u8 *s, s32 start, s32 end, f32 limit) {
    while (limit < text_area_tag_measure_range((u8 *)o, *o->f80, s, start, end)) {
        end--;
        if (end < start) {
            assert_fail(str_text_area_tag_cpp_pal, 0x7C9);
        }
    }
    return end;
}
