#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_0071AC10(void *arg0);
extern u8 *func_L00_0071AC50(u8 *object);
extern void mp_profile_editor_sync_fields(void *, s32);
extern void libc_strcpy(void *, void *);
extern s32 func_L00_00719B80(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern void func_L00_0071ABD8(void *, s32);
extern u8 *mp_menu_manager;
extern u8 D_003DB04D[];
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
        saved = func_L00_0071AC10(obj);
        p = *(u8 **)(screen + 0xB0);
        res = func_L00_00719B80(mp_menu_manager, p + 0x18, D_003DB04D + mp_edited_profile_index * 0x1E0, 0, *(s32 *)(p + 0x128) + 1, 1, p[0x49D], 0, 1);
        func_L00_0071ABD8(obj, saved);
        if (res == 1) {
            libc_strcpy(D_003DB04D + mp_edited_profile_index * 0x1E0, func_L00_0071AC50(obj));
            mp_profile_editor_sync_fields(screen, 0);
        }
        return 1;
    }
    return 0;
}
