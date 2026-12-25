#include "common.h"
#include "names/levels.h"

extern s32 mp_profile_editor_edit_name(void *);
extern s32 func_L00_00753930(void *);

/* Steps the menu state machine according to the state at 0x230. */
s32 func_L00_00752D80(u8 *screen) {
    s32 r = 0;
    u8 *o;
    switch (*(s32 *)(screen + 0x230)) {
    case 6:
        o = *(u8 **)(screen + 0xC8);
        (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x18))(o, 7);
        o = *(u8 **)(screen + 0xC8);
        if ((*(s32 (**)(void *))(*(u8 **)(o + 0x58) + 0x78))(o) != 0) {
            func_L00_00753930(screen);
        }
        r = 1;
        break;
    case 0:
        r = mp_profile_editor_edit_name(screen) != 0;
        break;
    case 7:
        r = func_L00_00753930(screen) != 0;
        break;
    }
    return r;
}
