#include "common.h"

typedef struct Widget {
    u8 pad0[0x1C];
    f32 scale;
    f32 height;
    u8 pad24[0x28];
    char *text;
    u8 pad50[0x14];
    s32 style;
} Widget;

u8 D_00220B64 = 1;
extern u8 D_00220B65;
extern s32 D_0021DE10;
extern f32 D_00220AC4;
extern struct { f32 v; } D_00220AC8;
extern f32 D_00220AE4;
extern struct { f32 v; } D_00220AFC;

extern void func_00454350(s32 font);
extern u8 func_00454A60(void);
extern s32 func_0050E420(u8 *arg0, u8 arg1);
extern void func_00454A68(s32 arg0);
extern s32 func_00457278(char *text, s32 length, f32 scale);
extern void func_0050C370(Widget *widget, f32 *pos, void *draw, s32 flag);

static inline f32 fit_scaled(char *text, f32 scale)
{
    if (text != 0 && scale != 0.0f) {
        return func_00457278(text, -1, scale * D_00220AC4) / D_00220AE4;
    }
    return 0.0f;
}

static inline f32 line_height(f32 height)
{
    return D_00220AFC.v * D_00220AC8.v * height;
}

/* The width of a text at scale 1, or 0 without one. */
static inline f32 fit(char *t) { return t != 0 ? func_00457278(t, -1, D_00220AC4) / D_00220AE4 : 0.0f; }
/* Draws a text widget with its scale and line height fitted to the text (or zeroed when it has no
 * text), then puts the two values back. */
void func_0050E7E0(Widget *widget, f32 *pos, void *draw, s32 flag)
{
    f32 scale = widget->scale;
    f32 height = widget->height;
    u8 font;

    if (widget->text == 0) {
        widget->scale = 0.0f;
        widget->height = 0.0f;
    } else {
        switch (widget->style) {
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
        if (D_00220B64 != 0 && (D_00220B65 == 0 || D_0021DE10 == 0)) {
            font = func_00454A60();
            func_00454A68(func_0050E420((u8 *)widget, 2));
            widget->scale = fit_scaled(widget->text, scale);
            widget->height = line_height(height);
            func_00454A68(font);
        } else {
widget->scale = fit(widget->text) * scale;
            widget->height = line_height(scale);
        }
    }
    func_0050C370(widget, pos, draw, flag);
    widget->scale = scale;
    widget->height = height;
}
