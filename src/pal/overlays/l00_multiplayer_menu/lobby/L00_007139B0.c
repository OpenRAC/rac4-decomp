/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/level_00.h"
extern int func_0045E850(int);
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
extern int mp_lobby_slots[];
/* For event 2 with no confirmation panel open, if in a lobby shows message 0x340C and leaves it
   without telling the leader. Returns 2 when handled, otherwise 1. */
int func_L00_007139B0(int event) {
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
    int x = func_0045E850(13324);
    int y = func_0045E850(13325);
    func_L00_0071D890(ctx, x, y, 4, func_L00_0071DD50, 0, 0.6f, 0);
    func_L00_00713698(0);

   }
   result = 2;
  }
 }
 return result;
}
