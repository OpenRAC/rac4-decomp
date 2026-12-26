#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct UiSpriteWidget {
    u32 f0, f4;
    const void *vtable;
    u32 flags;
    u32 f10;
    f32 x, y, width, height;
    u32 f24, f28, f2C;
    u32 color, f34, f38, f3C;
    s32 f40, f44, f48, f4C;
} UiSpriteWidget;
extern u8 ui_sprite_widget_vtable[];
extern UiSpriteWidget *gui_element_init(UiSpriteWidget *a0);

/* Builds the derived object: base constructor, method table, default scales and colour, flag 0x100. */
UiSpriteWidget *ui_sprite_widget_init(UiSpriteWidget *a0)
{
    gui_element_init(a0);
    a0->f40 = 0;
    a0->x = 0.5f;
    a0->width = 1.0f;
    a0->f4C = 0;
    a0->f48 = 0;
    a0->vtable = ui_sprite_widget_vtable;
    a0->y = 0.5f;
    a0->color = 0x60F00000;
    a0->height = 1.0f;
    a0->flags |= 0x100;
    return a0;
}
