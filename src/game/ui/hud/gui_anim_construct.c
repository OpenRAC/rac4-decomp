#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiAnim {
    s32 is_valid;
    u8 pad4[0x8 - 0x4];
    void *vtable;
    s32 unkC;
    s32 unk10;
    struct GuiElement *element;
    u8 unk18[0x18];
    u8 unk30[0x18];
    u8 unk48[0x18];
    u8 pad60[0x64 - 0x60];
    s32 unk64;
} GuiAnim;

typedef struct GuiElement {
    u8 pad0[0x38];
    s32 anim_index;
} GuiElement;

extern u8 gui_anim_vtable[];
extern void fill_words(void *, s32, s32);
extern u8 *gui_anim_parse_track(GuiAnim *, u8 *);
extern s32 ui_widget_construct(GuiAnim *);
extern s32 gui_layout_read_int(u8 *);
extern u8 *gui_layout_get_anim(s32, s32);

/* Builds an animation object for an element: clears its six tracks and, when the element names a
   valid animation in the resource data, parses every track of it. */
GuiAnim *gui_anim_construct(GuiAnim *anim, s32 resource, GuiElement *element) {
    s32 id;
    u8 *anim_data;
    u8 *p;
    s32 track_count;
    s32 i;

    ui_widget_construct(anim);
    anim->unkC = 0;
    anim->unk10 = 0;
    anim->unk64 = 0;
    anim->element = element;
    anim->vtable = gui_anim_vtable;
    fill_words(anim->unk18, 0, 0x18);
    fill_words(anim->unk30, 0xFF, 0x18);
    fill_words(anim->unk48, 0, 0x18);
    id = element->anim_index;
    if (element != NULL && id >= 0 && (anim_data = gui_layout_get_anim(resource, id)) != NULL) {
        i = 0;
        p = anim_data;
        track_count = gui_layout_read_int(p);
        p += 4;
        for (; p != NULL && i < track_count; i++) {
            p = gui_anim_parse_track(anim, p);
        }
        anim->is_valid = 1;
    } else {
        anim->element = NULL;
        anim->is_valid = 0;
    }
    return anim;
}
