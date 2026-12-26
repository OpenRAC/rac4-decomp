#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 id;
    char name[1];
} MenuPeer;

typedef struct {
    u8 pad00[0x3C];
    MenuPeer *peer;
} MenuPeerState;

extern const char *text_get(s32 id);
extern void mp_clan_challenge_send_refusal(void);
extern s32 libc_sprintf(s8 *destination, s8 *format, ...);
extern s32 mp_message_send(PalRequest761C88 *request);

extern char D_L00_00220B38[];
extern u8 mp_clan_challenge_text[];
extern s32 mp_clan_challenge_message_types_l00[];
extern s8 mp_clan_challenge_id_format[];

s32 mp_clan_incoming_challenge_id = -1;
s32 D_L00_00220B00 = -1;
s32 mp_clan_challenge_accepted_game_id = -1;
s32 mp_clan_challenge_accepted_world_id = -1;
u8 D_L00_00220B10 = 0;

/* Handle the response to the peer confirmation and queue the panel state. */
void mp_clan_challenge_show_confirm(void)
{
    PalConfirmationContext *ctx = (PalConfirmationContext *)mp_menu_manager;
    const char *text = text_get(0x33E9);
    s32 result = mp_menu_show_message_box_pal(ctx, (s32)text, (s32)mp_clan_challenge_text, 3, NULL, 0, 0.6f, 0);

    if (result == 1) {
        PalConfirmationPanel *panel;
        char *label = D_L00_00220B38;

        D_L00_00220B10 = result;
        text = text_get(0x33EA);
        mp_menu_show_message_box_pal(ctx, (s32)label, (s32)text, 4, NULL, 0, 0.6f, 0);
        panel = ctx->panel;
        if (panel->methods->status(panel) != 12) {
            ctx->pending_state = 12;
        }
    } else {
        mp_clan_challenge_send_refusal();
    }
}

/* Format and submit the peer request before updating the cached peer fields. */
void mp_clan_challenge_accept(s32 first, s32 second)
{
    PalRequest761C88 request;
    MenuPeer *peer;
    s32 id;
    s32 reset = -1;

    request.word_08 = mp_clan_incoming_challenge_id;
    request.word_00 = mp_clan_challenge_message_types_l00[1];
    request.word_04 = 1;
    peer = ((MenuPeerState *)mp_session_pal)->peer;
    id = peer->id;
    libc_sprintf((s8 *)request.text_1b, mp_clan_challenge_id_format, first, second, id, peer->name);
    mp_message_send(&request);

    mp_clan_incoming_challenge_id = reset;
    D_L00_00220B00 = id;
    mp_clan_challenge_accepted_world_id = first;
    mp_clan_challenge_accepted_game_id = second;
    D_L00_00220B10 = 0;
}
