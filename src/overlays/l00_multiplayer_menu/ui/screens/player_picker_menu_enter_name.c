#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *arg0);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_00739E80(void *arg0, s32 arg1, s32 arg2);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 mp_menu_show_text_entry(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
extern void *mp_player_lookup_find_by_name(u8 *arg0, s32 arg1);
extern void mp_lobby_must_abort(void);
extern void *mp_menu_manager;
extern u8 player_picker_blank_title[];
extern void *mp_session;

/* Asks the player to type a name, looks the player up and selects them; shows a popup when no
   player of that name is found. */
void player_picker_menu_enter_name(u8 *menu) {
    u8 name[16];
    u8 message[0x50];
    u8 *obj;
    void *vt;
    void *player;
    void *owner;
    f32 f;
    f32 neg;
    s32 result;

    neg = -1.0f;
    ((void (**)(void *))(*(u8 **)((u8 *)menu + 0x58) + 0x140))[0](menu);
    f = *(f32 *)(menu + 0xE64);
    name[0] = 0;
    obj = *(u8 **)((u8 *)mp_menu_manager + 0x100);
    if (f != neg) {
        vt = *(void **)(obj + 0x58);
        ((void (*)(void *, f32, f32))*(void **)((u8 *)vt + 0x2C))(obj, f, *(f32 *)(menu + 0xE68));
    }
    owner = mp_menu_manager;
    result = mp_menu_show_text_entry((u8 *)owner, player_picker_blank_title, name, 0, 0xF, 0, 0, (s32)mp_lobby_must_abort, 1);
    *(f32 *)(obj + 0x264) = neg;
    *(f32 *)(obj + 0x260) = neg;
    if (result != 2 && libc_strlen(name) != 0) {
        player = mp_player_lookup_find_by_name(*(u8 **)((u8 *)mp_session + 0x5C), name);
        if (player != 0) {
            if (*(s32 *)((u8 *)player + 0x48) >= 0) {
                func_00739E80(menu, *(s32 *)((u8 *)player + 0x48), (s32)name);
                return;
            }
        }
        libc_sprintf((s8 *)message, (s8 *)func_L00_005C9F50(0x1175), (s8 *)name);
        mp_menu_show_message_box(mp_menu_manager, (s32)player_picker_blank_title, (s32)message, 4, (s32)mp_lobby_must_abort, 0, 0, 0.6f);
    }
}
