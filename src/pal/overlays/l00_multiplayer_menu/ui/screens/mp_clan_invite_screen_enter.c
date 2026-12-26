#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x24];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[0x10B];
    s32 selected;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State game_settings;
extern u8 mp_message_deferred_dispatch_enabled, mp_message_prompt_dispatch_enabled;
extern char mp_clan_invite_blank_text[];
extern void mp_screen_setup_frame(s32, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern const char *text_get(s32);
extern void *mp_unread_message_icon_set_ntsc(void *);
extern void *mp_unread_message_label_set_ntsc(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Set up the two member list filters and activate both owner items. */
void mp_clan_invite_screen_enter(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    mp_screen_setup_frame((s32)menu, 0x2E, 0xFFFFFFFF);
    if (game_settings.xBD == 4) {
        mp_gui_element_move_by(menu->f240 | 0x30, -0.01f, 0.0f);
    }
    mp_screen_set_image(menu, 6, 1, 0x2B, 0x2A);
    mp_screen_set_image(menu, 7, 2, 3, 0xFFFFFFFF);
    {
        const char *first[2] = {mp_clan_invite_blank_text, text_get(0x100F)};
        ((Methods *)menu->fB0[4]->f58)->setItems(menu->fB0[4], 2, first);
        menu->fB0[4]->f58->f20(menu->fB0[4], 3, 0);
        ((Methods *)menu->fB0[4]->f58)->enable(menu->fB0[4], 1);
        ((Methods *)menu->fB0[4]->f58)->select(menu->fB0[4], 0);
        if (game_settings.xBD == 4) scale(menu->fB0[4], 0.9f);
        {
            const char *second[2] = {mp_clan_invite_blank_text, text_get(0x100C)};
            ((Methods *)menu->fB0[5]->f58)->setItems(menu->fB0[5], 2, second);
            menu->fB0[5]->f58->f20(menu->fB0[5], 3, 0);
            ((Methods *)menu->fB0[5]->f58)->enable(menu->fB0[5], 1);
            ((Methods *)menu->fB0[5]->f58)->select(menu->fB0[5], 0);
        }
    }
    mp_screen_start_widgets(menu);
    if (game_settings.xBD == 5) scale(menu->fB0[11], 0.8f);
    menu->fB0[1]->f58->f20(menu->fB0[1], 1, 0);
    menu->fB0[0]->f58->f20(menu->fB0[0], 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set_ntsc(menu->fB0[0]);
    mp_unread_message_label_set_ntsc(menu->fB0[1]);
    p->pending = 1;
    p->selected = -1;
}
