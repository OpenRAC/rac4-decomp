/* cflags: -O2 -G8 -Wuninitialized -Wa,-G0 -ffunction-sections */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
extern int func_0045E850(int);
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
struct Context *mp_menu_manager = 0;
extern int mp_lobby_slots[];
/* For event 2 with no confirmation panel open, if in a lobby shows message 0x340E and leaves it
   without telling the leader. Returns 2 when handled, otherwise 1. */
int func_L00_00713A78(int a1) {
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
    int x = func_0045E850(13326);
    int y = func_0045E850(13327);
    func_L00_0071D890(ctx, x, y, 4, func_L00_0071DD50, 0, 0.6f, 0);
    func_L00_00713698(0);

   }
   result = 2;
  }
 }
 return result;
}

extern s32 libc_sprintf(s8 *, s8 *, ...);
#include "pal/request_761c88.h"
extern int func_L00_0070D8B0(PalRequest761C88 *);
extern int D_00223510;

extern int D_00220B54;
extern int D_00220B58;
#include "pal/profile_001721E0.h"
extern char D_004BFB70[];
extern char D_00221720[];
/* Formats an online request and waits for completion or cancellation. */
int func_L00_00761C88(void *arg0, int arg1) {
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
    if (D_001721E0.region20.bytes[0x1BC]) {
        libc_sprintf((s8 *)request.text_1b,(s8 *)D_004BFB70,D_00220B54,D_00220B58,value,D_001721E0.region20.bytes+0x1BC);
    } else {
        libc_sprintf((s8 *)request.text_1b,(s8 *)D_00221720,D_00220B54,D_00220B58,value);
    }
    result = 1;
    do {
        finished = func_L00_0070D8B0(&request);
        if (finished) break;
        first = func_0045E850(11990);
        if (func_L00_0071D890(context, first, func_0045E850(13371), 24, func_L00_0071DD50, 0, 0.6f, 0)==16) {
            result=0;
            finished=1;
        }
    } while (!finished);
    return result;
}
