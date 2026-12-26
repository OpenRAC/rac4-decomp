#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Type1 {
    u32 f0, f4;
    const void *f8;
    u32 fC;
    u32 f10;
    u32 f14, f18, f1C, f20, f24, f28, f2C;
    u32 f30, f34;
    s32 f38;
    void *f3C;
    s32 f40, f44, f48, f4C, f50;
    u8 f54;
    s32 f58;
    f32 f5C;
    u8 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
} Type1;
extern u8 ui_label_widget_vtable[];
extern Type1 *gui_element_init(Type1 *a0);
extern void ui_label_widget_set_draw_flags(Type1 *a0, s32 a1, s32 a2);

/* Builds the derived object: base constructor, method table, defaults, then sets flag 2. */
Type1 *ui_label_widget_init(Type1 *a0)
{
    gui_element_init(a0);
    a0->f40 = 0;
    a0->f44 = 0;
    a0->f48 = 0;
    a0->f4C = 0;
    a0->f50 = 0;
    a0->f54 = 0;
    a0->f58 = 0;
    a0->f8 = ui_label_widget_vtable;
    a0->f30 = 0x80808080;
    a0->f5C = 1.0f;
    a0->f60 = 0x10;
    a0->f68 = 1.0f;
    a0->f6C = 1.0f;
    a0->f64 = 2;
    ui_label_widget_set_draw_flags(a0, 2, 1);
    return a0;
}
