#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[4];
    void (*label)(PalMenuItem *, const char *);
    u8 pad2C[0x1C];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
    u8 padA4[0x44];
    void (*text)(PalMenuItem *, const char *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 f260;
    u8 f264;
    u8 pad265[3];
    s32 f268;
    u8 pad26C[8];
    u8 f274;
    u8 pad275[0x10B];
    s32 selected, f384, f388, f38C;
    u8 f390;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State game_settings;
extern u8 mp_message_deferred_dispatch_enabled, mp_message_prompt_dispatch_enabled;
extern char mp_clan_empty_label[], mp_clan_screen_pair_format[];
extern s32 libc_sprintf(char *, const char *, ...);
typedef struct {
    u8 pad00[0x3C];
    char *profile;
} Session;
extern void mp_screen_setup_frame_pal(s32, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern const char *text_get(s32);
extern void *mp_unread_message_icon_set(void *);
extern void *mp_unread_message_label_set(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Configure the member screen, its filter labels and initial selection. */
void mp_clan_screen_enter(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    s32 i;
    mp_screen_setup_frame_pal((s32)menu, 0x2D, 0xFFFFFFFF);
    if (game_settings.xBD == 4) {
        mp_gui_element_move_by(menu->f240 | 0x2F, -0.01f, 0.0f);
    }
    ((Methods *)menu->fB0[4]->f58)->text(menu->fB0[4], ((Session *)mp_session_pal)->profile + 4);
    {
        const char *labels[2] = {mp_clan_empty_label, text_get(0x1A5A)};
        char buf[80];
        ((Methods *)menu->fB0[3]->f58)->setItems(menu->fB0[3], 2, labels);
        menu->fB0[3]->f58->f20(menu->fB0[3], 3, 0);
        ((Methods *)menu->fB0[3]->f58)->enable(menu->fB0[3], 1);
        ((Methods *)menu->fB0[3]->f58)->select(menu->fB0[3], 0);
        menu->fB0[10]->f58->f20(menu->fB0[10], 4, 0);
        menu->fB0[11]->f58->f20(menu->fB0[11], 4, 0);
        menu->fB0[12]->f58->f20(menu->fB0[12], 4, 0);
        if (game_settings.xBD == 5) scale(menu->fB0[17], 0.8f);
        else if (game_settings.xBD == 3) scale(menu->fB0[17], 0.9f);
        for (i = 0; i < 4; i++) {
            menu->fB0[6+i]->f58->f20(menu->fB0[6+i], 2, 0);
            ((Methods *)menu->fB0[6+i]->f58)->select(menu->fB0[6+i], 0);
        }
        libc_sprintf(buf, mp_clan_screen_pair_format, text_get(0x1334), text_get(0x1335));
        ((Methods *)menu->fB0[7]->f58)->label(menu->fB0[7], buf);
        libc_sprintf(buf, mp_clan_screen_pair_format, text_get(0x1336), text_get(0x1337));
        ((Methods *)menu->fB0[8]->f58)->label(menu->fB0[8], buf);
    }
    mp_screen_set_image(menu, 4, 1, 0x28, 0x2A);
    mp_screen_set_image(menu, 5, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    mp_screen_set_selection(menu, 10, 0);
    {
        u8 one = 1;
        p->f268 = 0;
        p->f260 = 0;
        p->f384 = 0;
        p->f388 = -1;
        p->f38C = -1;
        p->selected = 10;
        p->f274 = one;
        p->f264 = one;
        mp_message_deferred_dispatch_enabled = 1;
        mp_message_prompt_dispatch_enabled = 1;
    }
    mp_unread_message_label_set(menu->fB0[1]);
    mp_unread_message_icon_set(menu->fB0[0]);
    p->f390 = 0;
}
