#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_session_close_session(s32, s32);
extern s32 mp_session;

// Sends 0xF6D to the object, then 0xF6E or 0xF6F depending on `mp_session_close_session`'s result, and returns that result.
s32 lobby_list_menu_close_session(void *menu) {
    s32 result;
    void *methods;

    methods = *(void **)((u8 *)*(void **)((u8 *)menu + 0x100) + 0x58);
    ((void (*)(void *, s32))*(void **)((u8 *)methods + 0xE8))(*(void **)((u8 *)menu + 0x100), func_L00_005C9F50(0xF6D));
    result = mp_session_close_session(*(s32 *)((u8 *)mp_session + 0x64), 0);
    if (result != 0) {
        methods = *(void **)((u8 *)*(void **)((u8 *)menu + 0x100) + 0x58);
        ((void (*)(void *, s32))*(void **)((u8 *)methods + 0xE8))(*(void **)((u8 *)menu + 0x100), func_L00_005C9F50(0xF6E));
    } else {
        methods = *(void **)((u8 *)*(void **)((u8 *)menu + 0x100) + 0x58);
        ((void (*)(void *, s32))*(void **)((u8 *)methods + 0xE8))(*(void **)((u8 *)menu + 0x100), func_L00_005C9F50(0xF6F));
    }
    return result;
}
