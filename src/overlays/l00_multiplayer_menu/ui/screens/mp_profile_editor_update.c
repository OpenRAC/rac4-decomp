/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

s32 D_L00_002213D4 = 0;

extern void mp_profile_editor_reset_profile(void *);
extern void func_L00_00752858(void *);
extern void mp_profile_editor_reload_profile(void *);
extern s32 mp_profile_editor_handle_input(void *, s32 *);
extern void mp_profile_editor_save_and_close(void *);
extern s32 mp_profile_editor_leave(void *);
extern void mp_screen_set_hint(void *, u32);

/* Dispatch the current menu page and update the selected slot. */
s32 mp_profile_editor_update(u8 *obj, s32 arg1) {
    s32 result;
    s32 slot;
    u8 *entry;
    u8 *inner;

    result = 0;
    switch (D_L00_002213D4) {
    case 0:
        mp_profile_editor_reset_profile(obj);
        break;
    case 1:
        func_L00_00752858(obj);
        break;
    case 2:
        mp_profile_editor_reload_profile(obj);
        break;
    case 3:
        result = mp_profile_editor_handle_input(obj, &arg1);
        break;
    case 6:
        mp_profile_editor_save_and_close(obj);
        break;
    case 7:
        result = mp_profile_editor_leave(obj);
        break;
    }
    slot = *(s32 *)(obj + 0x230);
    if (slot != -1) {
        entry = *(u8 **)(((u32)slot << 2) + obj + 0xB0);
        inner = *(u8 **)(entry + 0x58);
        mp_screen_set_hint(obj, (*(s32 (**)(u8 *))(inner + 0x44))(entry));
    } else {
        mp_screen_set_hint(obj, 0xFFFFFFFF);
    }
    return result;
}

