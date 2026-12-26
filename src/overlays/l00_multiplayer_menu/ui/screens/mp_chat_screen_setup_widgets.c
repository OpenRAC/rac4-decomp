#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session;
extern s32 func_L00_005C9F50(s32);

/* Fills the chat screen's title and tab widgets and flags the channel object and the player list
   for a new request. */
void mp_chat_screen_setup_widgets(void *screen) {
    s32 sp;

    {
        u8 *a = *(u8 **)((u8 *)screen + 0xB8);
        (*(void (**)(void *, s32))(*(u8 **)(a + 0x58) + 0xE8))(a, *(s32 *)(mp_session + 0x3C) + 4);
    }
    sp = func_L00_005C9F50(0x1009);
    {
        u8 *b = *(u8 **)((u8 *)screen + 0xD0);
        (*(void (**)(void *, s32, s32 *))(*(u8 **)(b + 0x58) + 0x80))(b, 1, &sp);
    }
    {
        u8 *b = *(u8 **)((u8 *)screen + 0xD0);
        (*(void (**)(void *, s32, s32))(*(u8 **)(b + 0x58) + 0x20))(b, 3, 0);
    }
    {
        u8 *c = *(u8 **)((u8 *)screen + 0xCC);
        (*(void (**)(void *))(*(u8 **)(c + 0x58) + 0x7C))(c);
    }
    {
        u8 *o = *(u8 **)(mp_session + 0x60);
        *(u8 *)(o + 0x168) = 1;
        *(s32 *)(o + 0x16C) = 0x2710;
    }
    *(u8 *)((u8 *)screen + 0x260) = 1;
    {
        u8 *b = *(u8 **)((u8 *)screen + 0xD0);
        (*(void (**)(void *, s32))(*(u8 **)(b + 0x58) + 0xA0))(b, 1);
    }
    {
        u8 *c = *(u8 **)((u8 *)screen + 0xCC);
        (*(void (**)(void *, s32))(*(u8 **)(c + 0x58) + 0xA0))(c, 1);
    }
}
