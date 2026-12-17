/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"

typedef struct Draw Draw;
typedef struct Editor Editor;

typedef struct {
    u8 pad0[0x18];
    void (*draw)(Draw *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, char *, s32, s32, s32);
} DrawOps;

struct Draw {
    DrawOps *ops;
};

typedef struct {
    u8 pad0[0x20];
    s32 (*active)(Editor *);
    u8 pad24[8];
    s32 (*focused)(Editor *);
} EditorOps;

struct Editor {
    void *owner;
    s32 id, enabled;
    u8 padC[0xC];
    f32 x, y, z, width, height;
    s32 x2C, x30;
    u8 pad34[0x4C];
    Draw **resource;
    u8 pad84[0x1C];
    s32 xA0;
    u8 padA4[0xC];
    EditorOps *ops;
    u8 padB4[0x210];
    s32 x2C4;
    u8 pad2C8[0x14];
    s32 start, end;
    u8 pad2E4[0x210];
    s32 blink, visible, x4FC, x500, x504, x508;
};

extern char D_0019D520[];
extern u32 D_0016E634;
extern s32 func_01EF3DF4(void *);
extern void func_01F0C090(char *, s32);
extern void func_0011A518(void *, s32, s32);
extern void func_0011A370(void *, const void *, s32);
extern s32 func_0011AB04(char *);
extern void func_01EFC3A4(Editor *, Draw *, s32);

/* Draw the current slice of text and update the cursor blink. */
void func_01EFBDCC__pal(Editor *s, const char *text)
{
    char buffer[128];
    char *line;
    Draw *draw;
    s32 a, b, c;

    if (!func_01EF3DF4(s))
        return;
    draw = *s->resource;
    if (!draw)
        func_01F0C090(D_0019D520, 0x11E);
    if (!s->owner)
        func_01F0C090(D_0019D520, 0x11F);
    if (s->ops->active(s)) {
        b = s->x500;
        a = s->x504;
        c = s->x508;
    } else {
        b = s->x30;
        a = s->x2C;
        c = s->x4FC;
    }
    line = buffer;
    func_0011A518(line, 0, sizeof(buffer));
    func_0011A370(line, text + s->start, s->end - s->start);
    draw->ops->draw(draw, s->id, s->x, s->y, s->z, s->width, s->height, a, b, c,
                    s->enabled, line, func_0011AB04(line), s->x2C4, s->xA0);
    if (s->ops->focused(s) && s->enabled) {
        if (s->blink) {
            if (D_0016E634 % 30 == 0)
                s->visible = !s->visible;
            D_0016E634++;
            func_01EFC3A4(s, draw, s->visible);
        } else {
            func_01EFC3A4(s, draw, 1);
        }
    }
}
