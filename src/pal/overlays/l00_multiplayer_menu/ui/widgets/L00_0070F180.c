#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad00[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

extern const char *text_get(s32);
extern char D_L00_00220B38[];

static inline ConfirmationPanel *visible_panel(struct Context *ctx) {
    ConfirmationPanel *panel = ((ConfirmationContext *)ctx)->panel;
    if (panel == NULL) {
        return NULL;
    }
    return panel->visible == 1 ? panel : NULL;
}

/* For event 2 with no confirmation panel open, shows message 0x1732 and returns 2; otherwise
   returns 1. */
s32 func_L00_0070F180(s32 state) {
    s32 result = 1;
    struct Context *ctx = mp_menu_manager;
    if (state == 2) {
        ConfirmationPanel *panel = visible_panel(ctx);
        if (panel == NULL) {
            char *label = D_L00_00220B38;
            const char *text = text_get(0x1732);
            mp_menu_show_message_box_pal(ctx, (s32)label, (s32)text, 4, NULL, 0, 0.6f, 0);
            result = 2;
        }
    }
    return result;
}
