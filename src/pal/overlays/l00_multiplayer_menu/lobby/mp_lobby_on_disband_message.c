/* cflags: -O2 -G8 -Wuninitialized -Wa,-G0 -ffunction-sections */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern int text_get(int);
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
struct Context *mp_menu_manager = 0;
extern int mp_lobby_slots[];
/* For event 2 with no confirmation panel open, if in a lobby shows message 0x340E and leaves it
   without telling the leader. Returns 2 when handled, otherwise 1. */
int mp_lobby_on_disband_message(int a1) {
 int result = 1;
 PalConfirmationContext *ctx = (PalConfirmationContext *)mp_menu_manager;
 if (a1 == 2) {
  PalConfirmationPanel *p = ctx->panel;
  PalConfirmationPanel *q = NULL;
  if (p) { if (p->visible != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (mp_lobby_slots[0] != -1) ok = result;

   if (ok) {
    int x = text_get(13326);
    int y = text_get(13327);
    mp_menu_show_message_box_pal(ctx, x, y, 4, mp_lobby_must_abort, 0, 0.6f, 0);
    mp_lobby_leave(0);

   }
   result = 2;
  }
 }
 return result;
}

extern s32 libc_sprintf(s8 *, s8 *, ...);
#include "pal/request_761c88.h"
extern int mp_message_send(PalRequest761C88 *);
extern int D_00223510;

extern int mp_current_game_world_id;
extern int mp_current_game_id;
#include "pal/profile_001721E0.h"
extern char mp_lobby_game_invite_format[];
extern char mp_game_invite_format[];
/* Formats an online request and waits for completion or cancellation. */
int mp_lobby_send_game_invite(void *arg0, int arg1) {
    PalRequest761C88 request;
    int value, finished, result;
    void *context;
    int first;
    request.word_08 = arg1;
    request.word_00 = D_00223510;
    request.word_04 = 1;
    value = -1;
    if (*((unsigned char *)arg0 + 0x298)) value = D_L00_00220B00;
    context = mp_menu_manager;
    if (online_session_state_pal.region20.bytes[0x1BC]) {
        libc_sprintf((s8 *)request.text_1b,(s8 *)mp_lobby_game_invite_format,mp_current_game_world_id,mp_current_game_id,value,online_session_state_pal.region20.bytes+0x1BC);
    } else {
        libc_sprintf((s8 *)request.text_1b,(s8 *)mp_game_invite_format,mp_current_game_world_id,mp_current_game_id,value);
    }
    result = 1;
    do {
        finished = mp_message_send(&request);
        if (finished) break;
        first = text_get(11990);
        if (mp_menu_show_message_box_pal(context, first, text_get(13371), 24, mp_lobby_must_abort, 0, 0.6f, 0)==16) {
            result=0;
            finished=1;
        }
    } while (!finished);
    return result;
}
