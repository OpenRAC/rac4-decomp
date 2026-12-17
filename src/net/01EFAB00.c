/* cflags: @ee296 -Os -G0 -fno-gcse -falign-jumps=1 -falign-loops=1 -mno-split-addresses */
#include "common.h"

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

extern void func_01F0C090(char *, s32);
extern void *func_0011A518(void *, s32, s32);
extern void *func_0011A370(void *, void *, s32);

void func_01EFAB00(Text_EFAB00 *t, Font_EFAB00 *font) {
    char buf[0x80];
    s32 i;
    u32 len;
    s32 base;
    s32 sentinel;
    Span_EFAB00 *spans;

    i = 0;
    if (i >= t->fFC) return;
    base = t->fF0;
    sentinel = -1;
    spans = t->f118;
    goto check;
    do {
        len = t->f118[t->fF0 + i].end - t->f118[t->fF0 + i].start;
        if (len >= 0x80) {
            func_01F0C090(D_0019D240, 0x55B);
        }
        if ((s32)len > 0) {
            func_0011A518(buf, 0, 0x80);
            func_0011A370(buf, t->fB4 + t->f118[t->fF0 + i].start, len);
            buf[len] = 0;
            {
                f32 y = t->f1C + i * t->f164 + t->f170;
                f32 x = t->f18 + t->f16C;
                font->vt->draw(font, t->f4, t->f118[t->fF0 + i].f8, buf, len, t->f144, 0, 0,
                              x, y);
            }
        }
        i++;
        if (i >= t->fFC) break;
        base = t->fF0;
        sentinel = -1;
        spans = t->f118;
        base += i;
check:
        ;
    } while (spans[base].start != sentinel);
}
