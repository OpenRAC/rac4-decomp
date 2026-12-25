#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*DialogPredicate)(void);

extern s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern const char *func_L00_005C9F50(s32);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern char D_003F3E78[];

void *mp_menu_manager = 0;
s32 mp_clan_challenge_game = -1;
s32 mp_clan_challenge_target = -1;
s32 D_00220A54 = -1;
s32 D_00220A58 = -1;
u8 D_00220A5D = 0;
u8 D_00220A5E = 0;
u8 D_00220A5F = 0;

/* Displays the pending peer notification and clears its state. */
void func_L00_0070AED0(void)
{
    void *context = mp_menu_manager;
    const char *text;

    if (D_00220A5D != 0) {
        D_00220A5D = 0;
        text = func_L00_005C9F50(0x33E9);
        mp_menu_show_message_box(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
        mp_game_join_with_dialogs(D_00220A58, D_00220A54, 0, 0);
        return;
    }
    if (D_00220A5E != 0) {
        D_00220A5E = 0;
        mp_clan_challenge_game = -1;
        mp_clan_challenge_target = -1;
        text = func_L00_005C9F50(0x33ED);
        mp_menu_show_message_box(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
    } else {
        D_00220A5F = 0;
        mp_clan_challenge_game = -1;
        mp_clan_challenge_target = -1;
        text = func_L00_005C9F50(0x33EE);
        mp_menu_show_message_box(context, (s32)text, (s32)D_003F3E78, 4, 0, 0, 0.6f, 0);
    }
}
