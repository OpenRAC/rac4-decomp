#include "common.h"
#include "names/level_00.h"

extern u8 *mp_session, *mp_menu_manager;
extern s32 func_L00_007647B0(s32);
/* Selects menu state 5 or 7 after playing sound 0x3D. */
s32 func_L00_00726AA8(void) {
    u8 *p = *(u8 **)(mp_session + 0x3C);
    s32 state;
    if (*(s32 *)p == -1) {
        func_L00_007647B0(0x3D);
        *(s32 *)(mp_menu_manager + 0x118) = 7;
        return 1;
    } else {
        if (p[0x30] != 0) return 0;
        func_L00_007647B0(0x3D);
        state = 5;
    }
    *(s32 *)(mp_menu_manager + 0x118) = state;
    return 1;
}
