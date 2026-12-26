#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(PalMenuItem *, s32, s32);
    u8 pad24[0x24];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
    u8 padA4[0x40];
    void (*clear)(PalMenuItem *);
    void (*label)(PalMenuItem *, const char *);
    u8 padEC[0x34];
    f32 (*width)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 count, index, selected;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State game_settings;
extern u8 mp_message_deferred_dispatch_enabled, mp_message_prompt_dispatch_enabled;
typedef struct {
    s32 id;
    u8 pad04[4];
    char name[16];
} Entry;

extern Entry D_001E0CF0[];
extern char D_L00_004ECAA0[][64], mp_players_menu_names[][64];
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern s32 gui_element_set_visible_ntsc(s32, s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern void mp_screen_setup_frame(s32, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern const char *text_get(s32);
extern void *mp_unread_message_icon_set_ntsc(void *);
extern void *mp_unread_message_label_set_ntsc(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Populate the list from the eleven stored profiles and fit each displayed name. */
void mp_players_menu_enter(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    s32 i;

    mp_screen_setup_frame((s32)menu, 0x36, 0xFFFFFFFF);
    mp_screen_set_image(menu, 2, 1, 0x32, 0x33);
    mp_screen_set_image(menu, 3, 2, 3, 4);
    gui_element_set_visible_ntsc(menu->f240 | 0x23, 0);
    gui_element_set_visible_ntsc(menu->f240 | 0x24, 0);
    gui_element_set_visible_ntsc(menu->f240 | 0x22, 0);
    gui_element_set_visible_ntsc(menu->f240 | 0x51, 0);
    ((Methods *)menu->fB0[2]->f58)->setState(menu->fB0[2], 1, 0);
    mp_screen_start_widgets(menu);
    if (game_settings.xBD == 3) {
        f32 factor = 0.9f;
        scale(menu->fB0[22], factor);
        scale(menu->fB0[23], factor);
    } else if (game_settings.xBD == 5) {
        ((Methods *)menu->fB0[23]->f58)->label(menu->fB0[23], text_get(0x23C1));
    }
    for (i = 0; i < 11; i++) {
        ((Methods *)menu->fB0[8 + i]->f58)->clear(menu->fB0[8 + i]);
    }
    ((Methods *)menu->fB0[20]->f58)->setState(menu->fB0[20], 1, 0);
    p->index = -1;
    p->selected = -1;
    p->count = 0;
    {
        s32 capacity = 11;
        const char *names[capacity];
        Entry *entry;
        s32 k;
        for (k = capacity - 1; k >= 0; k--) {
            names[k] = D_L00_004ECAA0[k];
        }
        for (k = 0; k < 11; k++) {
            entry = &D_001E0CF0[k];
            if (entry->id >= 0) {
                f32 f;
                char *src, *dst;
                text_from_utf8_n_mp((s32)mp_players_menu_names[p->count], (s32)entry->name, 16);
                dst = D_L00_004ECAA0[p->count];
                src = mp_players_menu_names[p->count];
                f = ((Methods *)menu->fB0[4]->f58)->width(menu->fB0[4]);
                text_copy_truncated(dst, src, 0, f, gui_element_get_width_level(menu->f240 | 0x2F), 0.95f);
                p->count++;
            }
        }
        ((Methods *)menu->fB0[4]->f58)->setItems(menu->fB0[4], p->count, names);
        {
            s32 state = p->count > 0 ? 4 : 2;
            ((Methods *)menu->fB0[4]->f58)->setState(menu->fB0[4], state, 0);
        }
        ((Methods *)menu->fB0[4]->f58)->enable(menu->fB0[4], 1);
        ((Methods *)menu->fB0[1]->f58)->setState(menu->fB0[1], 1, 0);
        ((Methods *)menu->fB0[0]->f58)->setState(menu->fB0[0], 1, 0);
        mp_message_deferred_dispatch_enabled = 1;
        mp_message_prompt_dispatch_enabled = 1;
        mp_unread_message_icon_set_ntsc(menu->fB0[0]);
        mp_unread_message_label_set_ntsc(menu->fB0[1]);
    }
}
