#include "common.h"
#include "names/levels.h"

typedef struct MpSpriteWidget MpSpriteWidget;
typedef struct MpSpriteDesc MpSpriteDesc;

struct MpSpriteWidget {
    char _p0[0x5C];
    s32 element;
    s32 image_index;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    s32 color;
    s32 f78;
};

struct MpSpriteDesc {
    char _p0[0x40];
    s32 element;
    s32 image_index;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    s32 color;
};

void mp_widget_init(MpSpriteWidget *, MpSpriteDesc *);

/* Initializes the base widget and copies the element, image index, four floats and color from
   the descriptor. */
void mp_sprite_widget_init(MpSpriteWidget *widget, MpSpriteDesc *desc) {
    mp_widget_init(widget, desc);
    widget->element = desc->element;
    widget->image_index = desc->image_index;
    widget->f64 = desc->f48;
    widget->f6C = desc->f50;
    widget->f68 = desc->f4C;
    widget->f70 = desc->f54;
    widget->color = desc->color;
    widget->f78 = 0;
}
