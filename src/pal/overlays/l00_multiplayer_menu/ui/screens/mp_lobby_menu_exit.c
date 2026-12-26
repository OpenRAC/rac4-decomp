#include "common.h"
#include "pal/menu_handoff.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x2A8];
    PalMenuHandoffChild *child;
    u8 f2AC;
    u8 f2AD;
    u8 pad2AE[2];
    s32 f2B0;
    s32 f2B4;
} PalMenuHandoff;

/* Leaves the lobby page: restores the fields of the shared widget saved on entry and runs the
   base page cleanup. */
void mp_lobby_menu_exit(PalMultiplayerMenu *menu) {
    PalMenuHandoff *handoff = (PalMenuHandoff *)menu;
    PalMenuHandoffChild *child;
    u8 fA8;
    u8 fA9;

    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 0;
    child = handoff->child;
    child->methods->refresh(child);
    fA8 = handoff->f2AC;
    handoff->child->fA8 = fA8;
    fA9 = handoff->f2AD;
    handoff->child->fA9 = fA9;
    handoff->child->f250 = handoff->f2B0;
    handoff->child->f254 = handoff->f2B4;
    mp_screen_close_widgets(menu);
    mp_screen_release_resources((s32)menu);
}
