/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern int text_get(int);
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
extern int mp_lobby_slots[];
/* For event 2 with no confirmation panel open, if in a lobby shows message 0x340C and leaves it
   without telling the leader. Returns 2 when handled, otherwise 1. */
int mp_lobby_on_disbanded(int event) {
 int result = 1;
 PalConfirmationContext *ctx = (PalConfirmationContext *)mp_menu_manager;
 if (event == 2) {
  PalConfirmationPanel *p = ctx->panel;
  PalConfirmationPanel *q = NULL;
  if (p) { if (p->visible != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (mp_lobby_slots[0] != -1) ok = result;

   if (ok) {
    int x = text_get(13324);
    int y = text_get(13325);
    mp_menu_show_message_box_pal(ctx, x, y, 4, mp_lobby_must_abort, 0, 0.6f, 0);
    mp_lobby_leave(0);

   }
   result = 2;
  }
 }
 return result;
}
