/* cflags: @divpad */
#include "common.h"

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} Rect;

typedef struct {
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    s16 tx;
    s16 ty;
    s16 w;
    s16 h;
    s16 lineHeight;
    s16 flags;
    s16 dx;
    s16 dy;
    s16 shadowX;
    s16 shadowY;
} TextBox;

typedef struct {
    u8 pad0[0xC];
    char *fC;
    char *f10;
    s16 f14;
    s16 f16;
    u8 pad18[0x24 - 0x18];
    f32 f24;
    f32 f28;
    f32 f2C;
    u32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u16 f40;
    u8 pad42[0x50 - 0x42];
    u8 f50;
} Info;

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x28];
    void (*f28)(Widget *, s32, Rect *, s32);
} WidgetMethods;

struct Widget {
    u8 pad0[8];
    WidgetMethods *f8;
    u32 fC;
    u8 pad10[0x24 - 0x10];
    f32 f24;
    f32 f28;
    u8 pad2C[4];
    u32 f30;
    u32 f34;
    u8 pad38[0x40 - 0x38];
    Info *info;
    u8 f44;
    u8 pad45[3];
    f32 f48;
    f32 f4C;
};

extern u8 D_0021ECF4;
extern f32 D_00220AC4;
extern f32 D_00220AC8;
extern f32 D_00220ACC;
extern f32 D_00220AD0;
extern f32 D_00220AE4;
extern f32 D_00220AE8;
extern f32 D_00220B00;
extern char D_003DA900[];

extern void func_00454350(s32);
extern u8 func_00454A60(void);
extern void func_00454A68(s32);
extern void func_00454A70(f32, f32, f32, f32, u64, const void *, s32, s32, s32, u64, f32, f32);
extern void func_00455E78(TextBox *, f32, f32, u64, char *, s32, u64);
extern void func_004571E0(void);
extern void func_00457200(void);
extern void func_00457780(TextBox *, f32, u64, char *, s32, s32, void *, s32, u64, s32 *, s32 *);
extern void func_00501828(void);
extern void func_00501DD0(f32, f32, f32, f32);
extern void func_00501DF8(void);
extern void func_0050C368(void *, void *);
extern s32 func_0050EF68(Widget *, s32);

static inline u64 test_bit(u64 x, s32 n)
{
    return (x >> n) & 1;
}

static inline u32 fade(u32 color, f32 alpha)
{
    return (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
}

/* Sets a rectangle to the whole screen. */
static inline void set_rect(Rect *r)
{
    r->x0 = 0.0f;
    r->y0 = 0.0f;
    r->x1 = 1.0f;
    r->y1 = 1.0f;
    r->f10 = 0;
    r->f14 = 0;
}

static inline f32 half_width(Rect *r)
{
    return (r->x1 - r->x0) * 0.5f;
}

static inline f32 half_height(Rect *r)
{
    return (r->y1 - r->y0) * 0.5f;
}

/* Draws part of a text in a box given in screen fractions and reports the size and the place where the text ended. */
static inline void draw_part(TextBox *box, f32 line, f32 y, f32 *width, f32 *endX, u64 color, s32 length, s32 extra, f32 left, f32 x, char *text, f32 top, u64 shadow, f32 right, f32 scrollX, f32 *height, f32 scrollY, f32 *endY, f32 bottom, f32 scale, s32 flags)
{
    s32 lastX;
    s32 lastY;
    f32 scroll;
    s32 whole;
    s32 rest;

    lastX = 0;
    lastY = 0;
    box->x0 = left * D_00220AE4;
    box->x1 = right * D_00220AE4;
    box->y0 = top * D_00220AE8;
    box->y1 = bottom * D_00220AE8;
    box->tx = x * D_00220AE4;
    if (flags & 2) {
        box->ty = (top + (bottom - top) * 0.5f) * D_00220AE8;
    } else {
        box->ty = y * D_00220AE8;
    }
    scroll = scrollY * D_00220AE8;
    whole = scroll;
    box->ty += whole;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    rest = (scroll - whole) * 16.0f;
    if (scrollX != 0.0f || scrollY != 0.0f) {
        box->flags = flags | 8;
    }
    box->dy = rest;
    box->dx = (s32)(scrollX * D_00220AE4) << 4;
    box->lineHeight = line * D_00220AE8;
    func_00457780(box, scale * D_00220AC4, color, text, length, 1, D_003DA900, extra, shadow, &lastX, &lastY);
    *width = box->w;
    *height = box->h;
    *endX = (f32)lastX / D_00220AE4 + D_00220ACC;
    *endY = (f32)lastY / D_00220AE8 + D_00220AD0;
    func_00501828();
}

/* Draws a text in a box given in screen fractions and reports its size. */
static inline void draw_text(TextBox *box, f32 x, f32 *width, f32 left, s32 flags, f32 shadowX, f32 line, char *text, f32 top, f32 right, f32 *height, f32 y, u64 color, f32 bottom, f32 scrollX, f32 shadowY, f32 scrollY, u64 shadow, f32 scale)
{
    f32 scroll;
    s32 whole;
    s32 rest;

    box->x0 = left * D_00220AE4;
    box->x1 = right * D_00220AE4;
    box->y0 = top * D_00220AE8;
    box->y1 = bottom * D_00220AE8;
    box->tx = x * D_00220AE4;
    box->shadowX = shadowX * D_00220AE4;
    box->shadowY = shadowY * D_00220AE8;
    if (flags & 2) {
        box->ty = (top + (bottom - top) * 0.5f) * D_00220AE8;
    } else {
        box->ty = y * D_00220AE8;
    }
    scroll = scrollY * D_00220AE8;
    whole = scroll;
    box->ty += whole;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    rest = (scroll - whole) * 16.0f;
    if (scrollX != 0.0f || scrollY != 0.0f) {
        box->flags = flags | 8;
    }
    box->dy = rest;
    box->dx = (s32)(scrollX * D_00220AE4) << 4;
    box->lineHeight = line * D_00220AE8;
    box->flags |= 0x10;
    func_00455E78(box, scale * D_00220AC4, scale * D_00220AC8, color, text, -1, shadow);
    *width = box->w / D_00220AE4;
    *height = box->h / D_00220AE8;
    func_00501828();
}

/* Draws a text widget in its rectangle, faded by alpha, with an offset shadow first when it has one: a part of its text, one plain line, or the whole text in a box. */
void func_0050F598(Widget *widget, s32 parent, f32 alpha)
{
    Rect r;
    TextBox box;
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    u32 color;
    u32 shadow;
    s32 flags;
    u8 old;

    if (widget->info->fC == NULL && widget->info->f10 == NULL) {
        return;
    }
    switch (widget->info->f50) {
    case 1:
        func_00454350(1);
        break;
    case 2:
        func_00454350(0);
        break;
    case 0:
    default:
        func_00454350(0);
        break;
    }
    set_rect(&r);
    widget->f8->f28(widget, parent, &r, 1);
    func_0050C368(widget, &r);
    flags = 0;
    x = r.x0;
    y = r.y0;
    if (widget->info->f40 & 1) {
        flags = 1;
        x += half_width(&r);
    }
    if (!(widget->info->f40 & 2)) {
        flags |= 2;
        y += half_height(&r);
    }
    shadow = widget->f34;
    dx = widget->f24;
    dy = widget->f28;
    color = widget->f30;
    if (alpha < 0.999f) {
        color = fade(color, alpha);
        shadow = fade(shadow, alpha);
    }
    if (widget->info->f14 > 0) {
        if (test_bit(widget->fC, 6)) {
            Info *info;

            func_00457200();
            old = func_00454A60();
            func_00454A68(func_0050EF68(widget, 0x800));
            info = widget->info;
            draw_part(&box, info->f3C, y + dy, &width, &info->f28, shadow, info->f14, info->f16, r.x0 + dx, x + dx, info->f10, r.y0 + dy, shadow, r.x1 + dx, info->f34, &height, info->f38, &info->f2C, r.y1 + dy, info->f24, flags);
            func_00454A68(old);
            func_004571E0();
        }
        {
            Info *info;

            old = func_00454A60();
            func_00454A68(func_0050EF68(widget, 0x800));
            info = widget->info;
            draw_part(&box, info->f3C, y, &width, &info->f28, color, info->f14, info->f16, r.x0, x, info->f10, r.y0, info->f30, r.x1, info->f34, &height, info->f38, &info->f2C, r.y1, info->f24, flags);
            func_00454A68(old);
        }
    } else if (widget->info->f40 & 0x400) {
        func_00501DD0(r.x0, r.y0, r.x1, r.y1);
        x += widget->info->f34 + widget->f48 * 0.5f;
        y += widget->info->f38;
        if (test_bit(widget->fC, 6)) {
            func_00457200();
            old = func_00454A60();
            func_00454A68(func_0050EF68(widget, 0x800));
            func_00454A70((s32)((x + dx) * D_00220AE4), (s32)((y + dy - D_00220B00 * widget->info->f24) * D_00220AE8), widget->info->f24 * D_00220AC4, widget->info->f24 * D_00220AC8, shadow, widget->info->fC, -1, 1, 0, 0, 0.0f, 0.0f);
            func_00454A68(old);
            func_004571E0();
        }
        old = func_00454A60();
        func_00454A68(func_0050EF68(widget, 0x800));
        func_00454A70((s32)(x * D_00220AE4), (s32)((y - D_00220B00 * widget->info->f24) * D_00220AE8), widget->info->f24 * D_00220AC4, widget->info->f24 * D_00220AC8, color, widget->info->fC, -1, 1, 0, 0, 0.0f, 0.0f);
        func_00454A68(old);
        func_00501DF8();
    } else {
        if (func_0050EF68(widget, 0x1000)) {
            D_0021ECF4 = 0;
        }
        func_00501DD0(r.x0, r.y0, r.x1, r.y1);
        if (test_bit(widget->fC, 6)) {
            func_00457200();
            old = func_00454A60();
            func_00454A68(func_0050EF68(widget, 0x800));
            draw_text(&box, x + dx, &width, r.x0 + dx, flags, 0.0f, widget->info->f3C, widget->info->fC, r.y0 + dy, r.x1 + dx, &height, y + dy, shadow, r.y1 + dy, widget->info->f34, 0.0f, widget->info->f38, 0, widget->info->f24);
            func_00454A68(old);
            func_004571E0();
        }
        old = func_00454A60();
        func_00454A68(func_0050EF68(widget, 0x800));
        draw_text(&box, x, &width, r.x0, flags, dx, widget->info->f3C, widget->info->fC, r.y0, r.x1, &height, y, color, r.y1, widget->info->f34, dy, widget->info->f38, shadow, widget->info->f24);
        func_00454A68(old);
        func_00501DF8();
        D_0021ECF4 = 1;
    }
}
