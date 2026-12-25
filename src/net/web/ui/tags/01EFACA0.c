/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type3 {
    char _p0[0xC];
    void (*fC)(Type2 *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
};

struct Type2 {
    Type3 *f0;
};

typedef struct Type1 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
    char _pC[0xC];
    f32 f18;
    char _p1C[0xE8];
    f32 f104;
    f32 f108;
    char _p10C[0x20];
    s32 f12C;
    char _p130[0x8];
    s32 f138;
    char _p13C[0x28];
    f32 f164;
    char _p168[0x8];
    f32 f170;
} Type1;

/* Draws the text area's cursor when the third argument is set, in the highlight color if the tag
   is highlighted. */
void func_01EFACA0(Type1 *tag, Type2 *drawer, s32 visible) {
    s32 color;
    f32 y;

    if (visible != 0) {
        if (tag->f8 != 0) {
            color = tag->f138;
        } else {
            color = tag->f12C;
        }
        y = tag->f108 + tag->f170;
        drawer->f0->fC(drawer, tag->f4, color, 0, tag->f104, y, tag->f104, y + tag->f164, tag->f18, 2.0f);
    }
}
