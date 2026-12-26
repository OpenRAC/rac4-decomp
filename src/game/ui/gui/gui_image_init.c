#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Object {
    u32 unknown0[2];
    void *vtable;
    u8 unknownC[0x10];
    f32 x;
    f32 y;
    u8 unknown24[0x1C];
    s32 first;
    u32 color1;
    u32 color2;
    u32 color3;
    u16 selected;
    u16 unknown52;
    u8 count;
    u8 unknown55;
    u8 mode;
    u8 unknown57;
    void *resource;
} Object;
extern u8 gui_image_vtable[];
extern void *gui_element_init(void *storage);
extern void ui_image_widget_set_texture(Object *object, s32 selected);
extern void ui_image_widget_set_colors(Object *object, u32 firstColor, u32 secondColor,
                          u32 thirdColor, u32 fourthColor);

/* Constructs an image element: centered position, gray colors, no image selected and no source. */
Object *gui_image_init(void *storage)
{
    Object *object = storage;
    gui_element_init(storage);
    object->vtable = gui_image_vtable;
    object->first = 0;
    object->resource = 0;
    object->color1 = 0x80808080u;
    object->color2 = 0x80808080u;
    object->x = 0.5f;
    object->color3 = 0x80808080u;
    object->y = 0.5f;
    ui_image_widget_set_texture(object, 0);
    object->unknown52 = 0;
    object->count = 10;
    object->mode = 0;
    object->unknown55 = 0;
    ui_image_widget_set_colors(object, 0x80808080u, 0, 0, 0);
    return object;
}
