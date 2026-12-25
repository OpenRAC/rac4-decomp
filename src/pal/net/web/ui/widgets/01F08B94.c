/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 */
#include "common.h"

#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Draw Draw;
typedef struct Widget Widget;
typedef struct {
    u8 pad00[0x10];
    void (*text)(Draw *, s32, f32, f32, s32, char *, u32, s32, s32, char *);
    u8 pad14[0x30];
    void (*box)(Draw *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, f32, char *);
} DrawOps;
struct Draw { DrawOps *ops; };
typedef struct {
    u8 pad00[0x38];
    void *(*target)(Widget *);
    u8 pad3C[0xC];
    void (*update)(Widget *, s32);
} Methods;
struct Widget {
    u8 pad00[0x18];
    f32 x, y, z, width, height;
    s32 color, fill;
    u8 pad34[0x6C];
    char *style;
    u8 padA4[12];
    Methods *ops;
    s32 size, align, textColor;
    u8 padC0[4];
    u8 label[128];
};
typedef struct { u32 first, last, reserved, pending, f10, f14; } Range;
static inline s32 ordered(Range *r)
{
    return r->last >= r->first;
}

typedef struct {
    u8 pad00[0x8B7C];
    s32 state;
    u8 pad8B80[8];
    u32 total, current;
    Range a, b;
    u8 *root;
    u8 timer[16];
    s8 name[4];
} Progress;
typedef struct { Draw *draw; s32 f4, f8, fC, f10, f14; } Context;
extern Context web_element_context;
extern s8 D_0019E4B8[], D_0019E4D0[], D_0019E4E8[];
extern char D_0019E508[], D_0019E520[], D_0019E538[], D_0019E550[];
extern char D_0019E558[], D_0019E570[];
extern u64 D_0019E578[];
extern void *func_01EF33D4(s8 *, u8 *);
extern void *libc_memset(void *, s32, u32);
extern s32 func_01EF0C84(void *);
extern s32 libc_sprintf(char *, char *, ...);
extern double func_00131918(float);
extern double func_00130E90(double, double);
extern s32 func_001314C0(double);
extern void func_01F092E4(u8 *, u8 *, u8 *, s32, s32);

/* Draw the progress boxes, transfer counts, status and percentage. */
void func_01F08B94__pal(s32 progress_address)
{
    Progress *p = (Progress *)progress_address;
    Context context;
    char buf[128];
    s32 width, height;
    Draw *draw;
    Widget *rect, *text, *fill;
    void *target;
    s32 x, y, color, background;
    f32 ratio, rate;
    s32 seconds, percent;
    f32 tx, ty;
    s32 textColor;
    Range *a, *b;

    if (p->state != 1 && p->state != 3)
        return;
    context = web_element_context;
    draw = context.draw;
    width = 200;
    height = 30;
    ratio = (f32)p->current / (f32)p->total;
    rect = func_01EF33D4(D_0019E4B8, p->root);
    text = func_01EF33D4(D_0019E4D0, p->root);
    fill = func_01EF33D4(D_0019E4E8, p->root);
    if (rect) {
        target = rect->ops->target(rect);
        x = rect->x;
        y = rect->y;
        width = rect->width;
        height = rect->height;
        rect->ops->update(rect, 0);
        color = rect->color;
        background = rect->fill;
        draw->ops->box(draw, target, x, y, width, height, color, color, 1, 0, 0, 100000.0f, D_0019E508);
        if (fill) {
            target = fill->ops->target(fill);
            x = fill->x;
            y = fill->y;
            width = fill->width;
            height = fill->height;
            fill->ops->update(fill, 0);
            color = fill->color;
            background = fill->fill;
        }
        draw->ops->box(draw, target, x, y, (s32)(width * ratio), height, color, background, 1, 0, 0, 100000.0f, D_0019E520);
    }
    libc_memset(buf, 0, sizeof(buf));
    if (text) {
        x = text->x;
        y = text->y;
        seconds = func_01EF0C84(p->timer);
        rate = (f32)p->current / seconds;
        libc_sprintf(buf, D_0019E538, func_01EF0C84(p->timer), func_00131918(rate));
        draw->ops->text(draw, 0, (f32)x + width / 2, (f32)y - height * 3, -1, buf, libc_strlen(buf), 12, 1, D_0019E550);
        libc_sprintf(buf, D_0019E558, p->current, p->total);
        draw->ops->text(draw, 0, x, (f32)y - height * 2, -0x89, buf, libc_strlen(buf), 12, 0, D_0019E570);
        if (ordered(a = &p->a) && ordered(b = &p->b) && (a->pending || b->pending)) {
            __builtin_memcpy(buf, D_0019E578, 41);
            draw->ops->text(draw, 0, x, (f32)y - height, -0x89, buf, libc_strlen(buf), 12, 0, D_0019E570);
        }
        percent = func_001314C0(func_00130E90(func_00131918(ratio), 100.0));
        func_01F092E4((u8 *)p, (u8 *)buf, text->label, (s32)p->name, percent);
        text->ops->update(text, 0);
        tx = text->x;
        ty = text->y;
        textColor = text->textColor;
        draw->ops->text(draw, 0, tx, ty, textColor, buf, libc_strlen(buf), text->size, text->align, text->style);
    }
}
