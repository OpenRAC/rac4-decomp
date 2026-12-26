/* cflags: @ee29 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 clan_id;
    u8 pad04[0x30 - 0x04];
    u8 is_leader;
} ClanState;

typedef struct {
    u8 pad00[0x3C];
    ClanState *clans;
} MpSession;

typedef struct {
    u8 pad00[0xA8];
    u8 is_open;
} MessageBox;

typedef struct {
    u8 pad00[0x108];
    MessageBox *message_box;
    u8 pad10C[0x11C - 0x10C];
    s32 next_screen;
} MpMenuManager;

extern MpSession *mp_session[];
extern MpMenuManager *mp_menu_manager[];

static inline MpMenuManager *current_menu(void) {
    return mp_menu_manager[0];
}

static inline MessageBox *ready(MpMenuManager *base) {
    MessageBox *obj = base->message_box;
    MessageBox *selected = 0;
    if (obj != 0 && obj->is_open == 1) {
        selected = obj;
    }
    return selected;
}

/* Switches screens when the player turns out to lead a clan (state 8) or to belong to one (state
   5), unless a message box is open. Returns whether either applies. C adapted from rac3-decomp's func_L39_00695FC0. */
s32 mp_clan_join_screen_check(void) {
    ClanState *table = mp_session[0]->clans;
    MpMenuManager *base = mp_menu_manager[0];
    MpMenuManager *menu = current_menu();

    if (table->is_leader != 0) {
        if (ready(menu) == 0) {
            menu->next_screen = 8;
        }
        return 1;
    }
    if (table->clan_id >= 0) {
        if (ready(menu) == 0) {
            base->next_screen = 5;
        }
        return 1;
    }
    return 0;
}
