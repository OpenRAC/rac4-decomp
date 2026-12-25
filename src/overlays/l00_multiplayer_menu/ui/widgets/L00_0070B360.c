#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_menu_show_message_box(void *, u8 *, s32, s32, s32, s32, s32, f32);
extern u8 *mp_menu_manager;
extern u8 D_00220A78[];

/* For event 2 with no confirmation panel open, shows message 0x1732 and returns 2; otherwise
   returns 1. */
s32 func_L00_0070B360(s32 event) {
    s32 result;
    u8 *owner;
    u8 *o;
    u8 *e;

    result = 1;
    owner = mp_menu_manager;
    if (event == 2) {
        o = *(u8 **)(owner + 0x108);
        e = NULL;
        if (o != NULL) {
            e = (*(u8 *)(o + 0xA8) ^ 1) ? NULL : o;
        }
        if (e == NULL) {
            mp_menu_show_message_box(owner, D_00220A78, func_L00_005C9F50(0x1732), 4, 0, 0, 0, 0.6f);
            result = 2;
        }
    }
    return result;
}
