/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x24];
    void (*f24)(Type1 *, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, char *, s32, s32, s32, s32);
} Type2;
struct Type1 { Type2 *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char _pC[0xC];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    char _p34[0x4C];
    Type1 **f80;
    char _p84[0x1C];
    s32 fA0;
    char _pA4[0x10];
    s32 fB4;
    s32 fB8;
    char fBC[0xC8];
    s32 f184;
    s32 f188;
} Type3;
extern void assert_fail(void *, s32);
extern s32 libc_strlen(char *);
extern char D_0019D858[];
/* Draws a radio input with its label, using the highlight color when it is highlighted. */
void radio_input_tag_draw(Type3 *tag) {
    Type1 *drawer;
    s32 color;
    drawer = *tag->f80;
    if (drawer == NULL) {
        assert_fail(D_0019D858, 0x9B);
    }
    if (tag->f0 == 0) {
        assert_fail(D_0019D858, 0x9C);
    }
    color = tag->f8 ? tag->f188 : tag->f184;
    drawer->vt->f24(drawer, tag->f4, color, tag->f18, tag->f1C, tag->f20, tag->f24, tag->f28, tag->f2C, tag->f30,
               tag->f8, tag->fB8, tag->fBC, libc_strlen(tag->fBC), tag->fB4, 0, tag->fA0);
}
