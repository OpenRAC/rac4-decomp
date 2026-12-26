#include "common.h"
#include "pal/menu_handoff.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x2870];
    PalMenuHandoffChild *child;
    u8 f2874;
    u8 f2875;
    u8 pad2876[2];
    s32 f2878;
    s32 f287C;
} PalHandoff;

extern void *mp_unread_message_icon_set(void *);
extern void *mp_unread_message_label_set(void *);
/* Clear the handoff flags, refresh the child, and copy its menu fields. */
void mp_chat_screen_leave(PalMultiplayerMenu *menu) {
    PalHandoff *handoff = (PalHandoff *)menu;
    PalMenuHandoffChild *child;
    u8 fA8;
    u8 fA9;

    mp_message_deferred_dispatch_enabled = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_unread_message_icon_set(NULL);
    mp_unread_message_label_set(NULL);
    child = handoff->child;
    child->methods->refresh(child);
    handoff->child->f264 = 1;
    fA8 = handoff->f2874;
    handoff->child->fA8 = fA8;
    fA9 = handoff->f2875;
    handoff->child->fA9 = fA9;
    handoff->child->f250 = handoff->f2878;
    handoff->child->f254 = handoff->f287C;
    mp_screen_close_widgets(menu);
    mp_screen_release_resources((s32)menu);
}
