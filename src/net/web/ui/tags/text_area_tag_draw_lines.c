/* cflags: @ee296 -Os -G0 -fno-gcse -falign-jumps=1 -falign-loops=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s16 start;
    s16 end;
    s32 f4;
    s32 f8;
} Span_EFAB00;

typedef struct Font_EFAB00 Font_EFAB00;
struct Font_EFAB00 {
    struct {
        u8 pad0[0x10];
        void (*draw)(Font_EFAB00 *, s32, s32, char *, s32, s32, s32, s32, f32, f32);
    } *vt;
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x10];
    f32 f18;
    f32 f1C;
    u8 pad20[0x94];
    char *fB4;
    u8 padB8[0x38];
    s32 fF0;
    u8 padF4[8];
    s32 fFC;
    u8 pad100[0x18];
    Span_EFAB00 *f118;
    u8 pad11C[0x28];
    s32 f144;
    u8 pad148[0x1C];
    f32 f164;
    u8 pad168[4];
    f32 f16C;
    f32 f170;
} Text_EFAB00;

extern char D_0019D240[];

extern void assert_fail(char *, s32);
extern void *libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Draws the visible lines of a text area, stopping at the first unused line. */
void text_area_tag_draw_lines(Text_EFAB00 *tag, Font_EFAB00 *drawer) {
    char buf[0x80];
    s32 i;
    u32 len;
    s32 base;
    s32 sentinel;
    Span_EFAB00 *spans;

    i = 0;
    if (i >= tag->fFC) return;
    base = tag->fF0;
    sentinel = -1;
    spans = tag->f118;
    goto check;
    do {
        len = tag->f118[tag->fF0 + i].end - tag->f118[tag->fF0 + i].start;
        if (len >= 0x80) {
            assert_fail(D_0019D240, 0x55B);
        }
        if ((s32)len > 0) {
            libc_memset(buf, 0, 0x80);
            libc_memcpy(buf, tag->fB4 + tag->f118[tag->fF0 + i].start, len);
            buf[len] = 0;
            {
                f32 y = tag->f1C + i * tag->f164 + tag->f170;
                f32 x = tag->f18 + tag->f16C;
                drawer->vt->draw(drawer, tag->f4, tag->f118[tag->fF0 + i].f8, buf, len, tag->f144, 0, 0,
                              x, y);
            }
        }
        i++;
        if (i >= tag->fFC) break;
        base = tag->fF0;
        sentinel = -1;
        spans = tag->f118;
        base += i;
check:
        ;
    } while (spans[base].start != sentinel);
}
