#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern u8 *mp_session;

/* Configures two child widgets and sets a timer on the shared state. */
void mp_staging_reset_player_list(u8 *screen) {
    s32 v;
    u8 *c;
    u8 *g;

    v = func_L00_005C9F50(0x1009);
    c = *(u8 **)(screen + 0xD0);
    (*(void (**)(void *, s32, s32 *))(*(u8 **)(c + 0x58) + 0x80))(c, 1, &v);
    c = *(u8 **)(screen + 0xD0);
    (*(void (**)(void *, s32, s32))(*(u8 **)(c + 0x58) + 0x20))(c, 3, 0);
    c = *(u8 **)(screen + 0xCC);
    (*(void (**)(void *))(*(u8 **)(c + 0x58) + 0x7C))(c);
    g = *(u8 **)(mp_session + 0x60);
    g[0x168] = 1;
    *(s32 *)(g + 0x16C) = 10000;
    screen[0x260] = 1;
    c = *(u8 **)(screen + 0xD0);
    (*(void (**)(void *, s32))(*(u8 **)(c + 0x58) + 0xA0))(c, 1);
    c = *(u8 **)(screen + 0xCC);
    (*(void (**)(void *, s32))(*(u8 **)(c + 0x58) + 0xA0))(c, 1);
}
