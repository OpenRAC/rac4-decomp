#include "pal/l00_menu_choices.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    s32 (*set)(PalMenuItem *, s32, char **);
    u8 pad84[0xA0 - 0x84];
    void (*enable)(PalMenuItem *, s32);
} ModeMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 p244[0x1C];
    u8 active;
    s32 index, count;
    u8 single;
    s32 selection;
    u8 p274[0x5c4];
    u8 flag838;
    u8 p839[0x5cb];
    u8 flagE04;
} Menu;
typedef struct {
    u8 pad[0x3c];
    u8 *data;
} State;
extern State *mp_session_l00;
extern void popup_menu_layout(Menu *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 mp_menu_play_sound(s32);
extern char *text_get(int);
extern s32 mp_clan_refresh(u8 *, s32);
/* Sets up the game-mode choices of the multiplayer menu (one entry or four). */
void player_picker_menu_open(Menu *m) {
    mp_screen_push_layer((u8 *)&m->menu);
    mp_screen_open_frame(&m->menu, 22, 0xffffffffu);
    if (m->single)
        m->count = 1;
    else
        m->count = 4;
    popup_menu_layout(m);
    gui_element_set_visible(m->menu.f240 | 0x23, 0);
    gui_element_set_visible(m->menu.f240 | 0x21, 0);
    gui_element_set_visible(m->menu.f240 | 0x19, 0);
    gui_element_set_visible(m->menu.f240 | 0x18, 0);
    mp_screen_start_widgets(&m->menu);
    mp_menu_play_sound(186);
    ((ModeMethods *)m->menu.fB0[1]->f58)->enable(m->menu.fB0[1], 1);
    if (m->single) {
        char *one[] = {text_get(0xfcd)};
        ((ModeMethods *)m->menu.fB0[1]->f58)->set(m->menu.fB0[1], 1, one);
    } else {
        char *four[] = {text_get(0xfc1), text_get(0xfcd), text_get(0x10ed),
                        text_get(0xfd0)};
        PalMenuItem *item = m->menu.fB0[1];
        ((ModeMethods *)item->f58)->set(item, 4, four);
    }
    mp_clan_refresh(mp_session_l00->data, 0);
    m->flag838 = 1;
    m->flagE04 = 1;
    m->selection = -1;
    m->index = -1;
    m->active = 1;
}
