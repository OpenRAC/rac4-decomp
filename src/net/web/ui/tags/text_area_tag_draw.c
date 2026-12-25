/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/net.h"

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
extern void assert_fail(char *, s32);
extern void text_area_tag_draw_lines(Editor *, Draw *);
extern void func_01EFACA0(Editor *, Draw *, s32);
extern void text_area_tag_update_scroll_info(Editor *);

/* Draw the text box and blink its cursor. */
void text_area_tag_draw(Editor *tag)
{
    Draw *drawer;
    char text[16]; /* never used, but the disc keeps room for it in the frame */
    s32 a, b, c;

    if (func_01EF3DF4(tag)) {
        drawer = *tag->resource;
        if (!drawer)
            assert_fail(D_0019D240, 0x182);
        if (!tag->owner || !tag->xB4)
            assert_fail(D_0019D240, 0x183);
        if (tag->ops->active(tag)) {
            a = tag->x130;
            b = tag->x134;
            c = tag->x138;
        } else {
            a = tag->x30;
            b = tag->x2C;
            c = tag->x12C;
        }
        drawer->ops->draw(drawer, tag->id, b, a, c, tag->x, tag->y, tag->z, tag->width, tag->height, tag->enabled,
                        tag->x158, tag->x15C, tag->x160, tag->xA0, tag->x11C, tag->x120);
        text_area_tag_draw_lines(tag, drawer);
        if (tag->ops->focused(tag)) {
            if (tag->x124) {
                if (D_0016E5AC % 30 == 0)
                    tag->x128 = !tag->x128;
                D_0016E5AC++;
                if (tag->enabled)
                    func_01EFACA0(tag, drawer, tag->x128);
            } else if (tag->enabled) {
                func_01EFACA0(tag, drawer, 1);
            }
        }
        text_area_tag_update_scroll_info(tag);
    }
    if (*(s32 *)((u8 *)tag + 0xD4) < 0)
        assert_fail(D_0019D240, 0x1C8);
}
