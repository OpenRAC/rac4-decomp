/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/lobby/mp_lobby_on_disband_message.c (3b6f5efe). */
typedef struct {
    u8 pad00[0xA8];
    u8 visible;
} Panel;

typedef struct {
    u8 pad00[0x108];
    Panel *panel;
} Context;

extern s32 text_get(s32);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32 (*)(void), s32, f32, s32);
extern void mp_lobby_leave(s32);
extern s32 mp_lobby_slots[];

extern Context *mp_menu_manager;

/* For event 2 with no confirmation panel open, if in a lobby shows message 0x340E and leaves it
   without telling the leader. Returns 2 when handled, otherwise 1. */
s32 mp_lobby_on_disband_message(s32 event) {
    s32 result = 1;
    Context *ctx = mp_menu_manager;
    if (event == 2) {
        Panel *p = ctx->panel;
        Panel *q = NULL;
        if (p) {
            if (p->visible != 1) {
                p = 0;
            }
            q = p;
        }
        if (!q) {
            s32 ok = 0;
            if (mp_lobby_slots[0] != -1) {
                ok = result;
            }
            if (ok) {
                s32 x = text_get(0x340E);
                s32 y = text_get(0x340F);
                mp_menu_show_message_box(ctx, x, y, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                mp_lobby_leave(0);
            }
            result = 2;
        }
    }
    return result;
}
