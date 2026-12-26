#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*DialogPredicate)(void);

extern s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern const char *func_L00_005C9F50(s32);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern char mp_clan_challenge_notice_text[];

void *mp_menu_manager = 0;
s32 mp_clan_challenge_game = -1;
s32 mp_clan_challenge_target = -1;
s32 mp_clan_challenge_accepted_game_id = -1;
s32 mp_clan_challenge_accepted_world_id = -1;
u8 mp_clan_challenge_accept_notice_pending = 0;
u8 mp_clan_challenge_decline_notice_pending = 0;
u8 mp_clan_challenge_reply_text_notice_pending = 0;

/* Displays the pending peer notification and clears its state. */
void mp_clan_challenge_show_notices(void)
{
    void *context = mp_menu_manager;
    const char *text;

    if (mp_clan_challenge_accept_notice_pending != 0) {
        mp_clan_challenge_accept_notice_pending = 0;
        text = func_L00_005C9F50(0x33E9);
        mp_menu_show_message_box(context, (s32)text, (s32)mp_clan_challenge_notice_text, 4, 0, 0, 0.6f, 0);
        mp_game_join_with_dialogs(mp_clan_challenge_accepted_world_id, mp_clan_challenge_accepted_game_id, 0, 0);
        return;
    }
    if (mp_clan_challenge_decline_notice_pending != 0) {
        mp_clan_challenge_decline_notice_pending = 0;
        mp_clan_challenge_game = -1;
        mp_clan_challenge_target = -1;
        text = func_L00_005C9F50(0x33ED);
        mp_menu_show_message_box(context, (s32)text, (s32)mp_clan_challenge_notice_text, 4, 0, 0, 0.6f, 0);
    } else {
        mp_clan_challenge_reply_text_notice_pending = 0;
        mp_clan_challenge_game = -1;
        mp_clan_challenge_target = -1;
        text = func_L00_005C9F50(0x33EE);
        mp_menu_show_message_box(context, (s32)text, (s32)mp_clan_challenge_notice_text, 4, 0, 0, 0.6f, 0);
    }
}
