#include "common.h"
#include "names/game.h"
typedef struct ImageWidget ImageWidget;
typedef struct {
    char pad[0x14];
    s32 (*supports)(ImageWidget *, u32);
} Vtable;
typedef struct {
    f32 x, y;
} Pair;
struct ImageWidget {
    s32 f0, f4;
    Vtable *vtable;
    s32 flags;
    f32 angle;
    Pair f14, f1C, f24;
    s32 f2C, color, shadow_color, f38, f3C;
    f32 f40;
    u32 color1, color2, color3;
    u16 texture, bank;
    u8 duration, timer, state, f57;
    void *anim;
};
extern s32 gui_element_copy(ImageWidget *, ImageWidget *);
/* Copies an image widget from src into dst when src reports being of kind 1; returns 1 if it
   copied, else 0. */
s32 ui_image_widget_copy(ImageWidget *dst, ImageWidget *src)
{
    if (src->vtable->supports(src, 1)) {
        gui_element_copy(dst, src);
        dst->flags = src->flags;
        dst->angle = src->angle;
        dst->f14 = src->f14;
        dst->f1C = src->f1C;
        dst->f24 = src->f24;
        dst->color = src->color;
        dst->shadow_color = src->shadow_color;
        dst->f40 = src->f40;
        dst->color1 = src->color1;
        dst->color2 = src->color2;
        dst->color3 = src->color3;
        dst->texture = src->texture;
        dst->bank = src->bank;
        dst->duration = src->duration;
        dst->timer = src->timer;
        dst->state = src->state;
        dst->anim = src->anim;
        return 1;
    }
    return 0;
}
