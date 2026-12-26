#include "ui_object.h"
#include "names/game.h"

// Initialize a record and its associated state using the supplied identifier or a generated one.
extern s32 gui_id_base_next(void);
extern void gui_group_set_flag(s32, s32, s32);
/* Resets an animated widget record and creates its page element, generating an id when none is
   given. */
void ui_anim_init(void *anim, s32 element_id) {
    u8 *object = (u8 *)anim;
    s32 id = element_id;
    *(f32 *)(object + 0) = 1.0f;
    *(s32 *)(object + 4) = 0;
    *(s32 *)(object + 8) = 0;
    *(s32 *)(object + 0xC) = 0;
    *(s32 *)(object + 0x10) = 0;
    object[0x24] = 0;
    *(s32 *)(object + 0x28) = 0;
    if (*(s32 *)(object + 0x2C) == 0) {
        if (id == 0) id = gui_id_base_next();
        *(s32 *)(object + 0x2C) = id;
    }
    gui_group_create(*(s32 *)(object + 0x2C));
    gui_group_set_flag(*(s32 *)(object + 0x2C), 1, 1);
}
