#include "common.h"
#include "names/game.h"
typedef struct { u8 pad[8]; void (*request_frame)(void *, u32); void (*fC)(void *); } GuiAnimationVtable;
typedef struct { s32 type; GuiAnimationVtable *vtable; } GuiAnimation;
typedef struct { u8 pad0[0xC]; s32 flags; u8 pad1[0x40]; u16 texture; u8 pad52[4]; u8 state; u8 pad57; GuiAnimation *anim; } ImageWidget;
/* Sets an image widget's texture number; when it changes to a non-zero one with an animation
   object, requests texture - 1 from it, or only sets the widget state to 4 when flag 0x8000 is
   set. */
void ui_image_widget_set_texture(ImageWidget *widget, s32 texture) {
    GuiAnimation *obj;
    if ((widget->texture != texture) && ((widget->texture = texture) != 0) && (obj = widget->anim, obj != 0)) {
        if ((obj->type ^ 4) == 0) obj->vtable->fC(obj);
        if (widget->flags & 0x8000) {
            widget->state = 4;
            return;
        }
        widget->anim->vtable->request_frame(widget->anim, texture - 1);
    }
}
