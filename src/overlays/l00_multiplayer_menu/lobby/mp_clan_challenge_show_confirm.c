/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*PalDialogPredicate)(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);
struct Context;
extern struct Context *mp_menu_manager;

typedef struct PalConfirmationPanel PalConfirmationPanel;

typedef struct {
    u8 pad00[0x144];
    s32 (*status)(PalConfirmationPanel *);
} PalConfirmationMethods;

struct PalConfirmationPanel {
    u8 pad00[0x58];
    const PalConfirmationMethods *methods;
    u8 pad5C[0x4C];
    u8 visible;
};

typedef struct {
    u8 pad00[0x108];
    PalConfirmationPanel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} PalConfirmationContext;

extern const char *text_get(s32 id);
extern void mp_clan_challenge_send_refusal(void);
extern u8 mp_clan_challenge_text_l00[];
extern char D_L00_00220A78[];
u8 D_L00_00220A60 = 0;

/* Handle the response to the peer confirmation and queue the panel state. */
void mp_clan_challenge_show_confirm(void)
{
    PalConfirmationContext *ctx = (PalConfirmationContext *)mp_menu_manager;
    const char *text = text_get(0x33E9);
    s32 result = mp_menu_show_message_box(ctx, (s32)text, (s32)mp_clan_challenge_text_l00, 3, NULL, 0, 0.6f, 0);

    if (result == 1) {
        PalConfirmationPanel *panel;
        char *label = D_L00_00220A78;

        D_L00_00220A60 = result;
        text = text_get(0x33EA);
        mp_menu_show_message_box(ctx, (s32)label, (s32)text, 4, NULL, 0, 0.6f, 0);
        panel = ctx->panel;
        if (panel->methods->status(panel) != 12) {
            ctx->pending_state = 12;
        }
    } else {
        mp_clan_challenge_send_refusal();
    }
}
