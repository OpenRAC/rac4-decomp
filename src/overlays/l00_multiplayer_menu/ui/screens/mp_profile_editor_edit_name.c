#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_text_entry_adopt_keyboard(void *arg0);
extern u8 *mp_text_entry_get_trimmed_text(u8 *object);
extern void mp_profile_editor_sync_fields(void *, s32);
extern void libc_strcpy(void *, void *);
extern s32 mp_menu_show_text_entry(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern void mp_text_entry_set_keyboard_type(void *, s32);
extern u8 *mp_menu_manager;
extern u8 mp_profile_names[];
s32 mp_edited_profile_index = 0;

/* Unless a message box is open, shows the keyboard for the edited profile's name and, if
   confirmed, copies the text into the record and reloads the widgets. Returns 1 when the
   keyboard was shown. */
s32 mp_profile_editor_edit_name(u8 *screen) {
    u8 *h = *(u8 **)(mp_menu_manager + 0x108);
    u8 *r = 0;
    u8 *p;
    u8 *obj;
    s32 saved;
    s32 res;
    if (h != 0) {
        if (h[0xA8] == 1) {
            r = h;
        }
    }
    if (r == 0) {
        obj = *(u8 **)(mp_menu_manager + 0x100);
        saved = mp_text_entry_adopt_keyboard(obj);
        p = *(u8 **)(screen + 0xB0);
        res = mp_menu_show_text_entry(mp_menu_manager, p + 0x18, mp_profile_names + mp_edited_profile_index * 0x1E0, 0, *(s32 *)(p + 0x128) + 1, 1, p[0x49D], 0, 1);
        mp_text_entry_set_keyboard_type(obj, saved);
        if (res == 1) {
            libc_strcpy(mp_profile_names + mp_edited_profile_index * 0x1E0, mp_text_entry_get_trimmed_text(obj));
            mp_profile_editor_sync_fields(screen, 0);
        }
        return 1;
    }
    return 0;
}
