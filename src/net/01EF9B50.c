/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"

typedef struct Editor Editor;
typedef struct Draw Draw;

typedef struct {
    u8 pad0[0x48];
    void (*draw)(Draw *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, f32, s32, s32, s32);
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
    s32 xB4;
    u8 padB8[0x64];
    s32 x11C, x120, x124, x128, x12C, x130, x134, x138;
    u8 pad13C[0x1C];
    f32 x158, x15C, x160;
};

extern char D_0019D240[];
extern u32 D_0016E5AC;
extern s32 func_01EF3DF4(void *);
extern void func_01F0C090(char *, s32);
extern void func_01EFAB00(Editor *, Draw *);
extern void func_01EFACA0(Editor *, Draw *, s32);
extern void func_01EFA064(Editor *);

/* Draw the text box and blink its cursor. */
void func_01EF9B50(Editor *s)
{
    Draw *draw;
    char text[16]; /* never used, but the disc keeps room for it in the frame */
    s32 a, b, c;

    if (func_01EF3DF4(s)) {
        draw = *s->resource;
        if (!draw)
            func_01F0C090(D_0019D240, 0x182);
        if (!s->owner || !s->xB4)
            func_01F0C090(D_0019D240, 0x183);
        if (s->ops->active(s)) {
            a = s->x130;
            b = s->x134;
            c = s->x138;
        } else {
            a = s->x30;
            b = s->x2C;
            c = s->x12C;
        }
        draw->ops->draw(draw, s->id, b, a, c, s->x, s->y, s->z, s->width, s->height, s->enabled,
                        s->x158, s->x15C, s->x160, s->xA0, s->x11C, s->x120);
        func_01EFAB00(s, draw);
        if (s->ops->focused(s)) {
            if (s->x124) {
                if (D_0016E5AC % 30 == 0)
                    s->x128 = !s->x128;
                D_0016E5AC++;
                if (s->enabled)
                    func_01EFACA0(s, draw, s->x128);
            } else if (s->enabled) {
                func_01EFACA0(s, draw, 1);
            }
        }
        func_01EFA064(s);
    }
    if (*(s32 *)((u8 *)s + 0xD4) < 0)
        func_01F0C090(D_0019D240, 0x1C8);
}
