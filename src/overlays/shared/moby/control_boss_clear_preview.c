/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1BC];
    s32 f1BC;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
};

s32 moby_preview_reset();
s32 font_set_color_codes_level(s32);

/* Stores the value at pvars+0x1BC, runs `moby_preview_reset` and turns text color codes off. */
void control_boss_clear_preview(Type1 *moby, s32 value) {
    moby->pvars->f1BC = value;
    moby_preview_reset();
    font_set_color_codes_level(0);
}
