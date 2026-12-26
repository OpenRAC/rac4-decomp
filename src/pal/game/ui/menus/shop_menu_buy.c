
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad[8];
    s32 *f8;
    char pad2[0xC];
} Ent;

typedef struct {
    char pad[0x34];
    Ent *f34;
    char pad2[0x1C];
    s32 f54;
} Cfg;

typedef struct {
    char pad0[4];
    s32 f4;
    char pad1[0x13A8];
    u8 b13B0;
    u8 b13B1;
} Big;

extern Cfg shop_menu_list_short;
extern Big shop_menu_short;
s32 D_0021FC5C = 0;
s32 D_0021FC58 = 0;
extern s32 shop_menu_entry_is_unlocked(void *);
extern s32 vendor_buy_item_ntsc(s32 *, s32, s32);
extern void ui_play_sound_ntsc(s32);

/* Entry selected by `shop_menu_list_short`.f54, or 0 when the index is negative. */
static inline Ent *func_004D6590_current(void)
{
    Cfg *cfg = &shop_menu_list_short;

    if (cfg->f54 < 0)
        return 0;
    return &cfg->f34[cfg->f54];
}

/* When accepted, buys or selects the highlighted shop entry and plays a sound that depends on
   its type and on whether the selection of that extra changes. */
void shop_menu_buy(s32 accepted)
{
    s32 *s0;
    s32 v;
    s32 prev;
    s32 cur;

    if (accepted == 0)
        return;

    s0 = func_004D6590_current()->f8;

    if (shop_menu_entry_is_unlocked(s0) == 0) {
        shop_menu_short.b13B1 = 1;
        shop_menu_short.b13B0 = 1;
    }

    vendor_buy_item_ntsc(s0, 0, 0);
    shop_menu_short.f4 |= 5;

    v = s0[0];
    if ((u32)(v - 0xA) < 2) {
        prev = (v == 0xB) ? D_0021FC5C : D_0021FC58;
        cur = s0[1];
        if (prev != cur) {
            if (s0[0] == 0xB)
                D_0021FC5C = cur;
            else if (s0[0] == 0xA)
                D_0021FC58 = cur;
            if (s0[2] > 0)
                ui_play_sound_ntsc(0x21);
            else
                ui_play_sound_ntsc(0x16);
        } else {
            ui_play_sound_ntsc(4);
        }
    } else if (v == 8) {
        ui_play_sound_ntsc(0x3A);
    } else if (v == 9) {
        ui_play_sound_ntsc(0x39);
    }
}
