#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x30];
    void (*select)(PalMenuItem *, s32);
    void (*fade)(PalMenuItem *, s32, f32, f32);
    u8 pad5C[4];
    void (*flag)(PalMenuItem *, s32, s32);
    u8 pad64[0x40];
    void (*setValue)(PalMenuItem *, s32);
    u8 padA8[0x24];
    void (*limit)(PalMenuItem *, s32);
    u8 padD0[0x18];
    void (*setText)(PalMenuItem *, char *);
    u8 padEC[0x40];
    s32 (*bind)(PalMenuItem *, s32, ...);
} Methods;

typedef union {
    PalMultiplayerMenu menu;
    struct { u8 pad00[0xA0]; s32 state; } navigation;
} MenuView;

typedef struct {
    MenuView view;
    u8 pad244[0x1C];
    char name[64];
    u8 saved;
    u8 pad2A1[3];
    s32 values[1];
} Obj;

typedef struct { u8 pad00[0x34]; char *player; } Service;
typedef struct { s32 id; u32 label; } Entry;
typedef struct { PalMenuItem *a, *b, *c, *d, *e, *f, *g, *h, *i, *j; } ItemGroup;
extern u8 mp_message_deferred_dispatch_enabled, mp_message_prompt_dispatch_enabled, D_L00_00220B10;
typedef struct { Entry pair[2]; } EntryPair;
extern EntryPair create_game_menu_prompt_labels;

extern void mp_screen_setup_frame_pal(s32, s32, u32);
extern s32 gui_element_set_text_level_pal(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern char *libc_strcpy(char *, const char *);
extern u32 libc_strlen(const char *);
extern const char *text_get(s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern void create_game_menu_load_settings(Obj *, s32 *);
extern void create_game_menu_set_mode_options(Obj *);
extern void create_game_menu_apply_map(Obj *);
extern void create_game_menu_update_option_state(void *);
extern void *mp_unread_message_label_set(void *);
extern void *mp_unread_message_icon_set(void *);

static inline Methods *methods(PalMenuItem *item)
{
    return (Methods *)item->f58;
}

static inline void mode(PalMenuItem *item, s32 value)
{
    item->f58->f20(item, value, 0);
}

/* Set up the multiplayer options screen and fill the game name. */
void create_game_menu_open(Obj *p)
{
    PalMultiplayerMenu *menu = &p->view.menu;
    u32 i;
    s32 j;

    mp_screen_setup_frame_pal((s32)menu, 0x2D, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    {
        EntryPair copy = create_game_menu_prompt_labels;
        for (i = 0; i < 2; i++)
            gui_element_set_text_level_pal(menu->f240 | copy.pair[i].id, copy.pair[i].label);
    }
    mp_screen_set_selection(menu, 0x22, 0);
    mode(menu->fB0[35], 4);
    mode(menu->fB0[36], 4);
    mode(menu->fB0[37], 4);
    mode(menu->fB0[38], 2);
    mode(menu->fB0[39], 2);
    mode(menu->fB0[40], 2);
    mode(menu->fB0[41], 2);
    mode(menu->fB0[1], 1);
    mode(menu->fB0[0], 1);
    for (j = 2; j < 34; j++) {
        PalMenuItem *item = menu->fB0[j];
        methods(item)->select(item, 0);
        item = menu->fB0[j];
        methods(item)->flag(item, 0x40, 1);
    }
    methods(menu->fB0[2])->fade(menu->fB0[2], 1, 1.0f, 0.0f);
    methods(menu->fB0[3])->fade(menu->fB0[3], 1, 0.25f, 0.0f);
    methods(menu->fB0[4])->fade(menu->fB0[4], 1, 0.25f, 0.0f);
    methods(menu->fB0[5])->fade(menu->fB0[5], 1, 0.25f, 0.0f);
    methods(menu->fB0[7])->fade(menu->fB0[7], 1, 0.25f, 0.0f);
    methods(menu->fB0[8])->fade(menu->fB0[8], 1, 0.25f, 0.0f);
    methods(menu->fB0[9])->fade(menu->fB0[9], 1, 0.25f, 0.0f);
    methods(menu->fB0[28])->fade(menu->fB0[28], 1, 0.25f, 0.0f);
    methods(menu->fB0[20])->fade(menu->fB0[20], 1, 0.25f, 0.0f);
    methods(menu->fB0[21])->fade(menu->fB0[21], 1, 0.25f, 0.0f);
    methods(menu->fB0[32])->fade(menu->fB0[32], 1, 0.25f, 0.0f);
    gui_element_set_visible(menu->f240 | 0x18, 0);
    gui_element_set_visible(menu->f240 | 0x19, 0);
    gui_element_set_visible(menu->f240 | 0x17, 0);
    mode(menu->fB0[13], 0);
    mode(menu->fB0[14], 0);
    mode(menu->fB0[15], 0);
    mode(menu->fB0[16], 0);
    mode(menu->fB0[17], 0);
    mode(menu->fB0[18], 0);
    mode(menu->fB0[19], 0);
    mode(menu->fB0[20], 0);
    mode(menu->fB0[21], 0);
    mode(menu->fB0[22], 0);
    mode(menu->fB0[23], 0);
    mode(menu->fB0[24], 0);
    mode(menu->fB0[25], 0);
    mode(menu->fB0[26], 0);
    mode(menu->fB0[27], 0);
    mode(menu->fB0[28], 0);
    mode(menu->fB0[29], 0);
    mode(menu->fB0[30], 0);
    mode(menu->fB0[31], 0);
    mode(menu->fB0[32], 0);
    mode(menu->fB0[33], 0);
    mode(menu->fB0[6], 0);
    methods(menu->fB0[34])->bind(menu->fB0[34], 10, (ItemGroup){
        menu->fB0[2], menu->fB0[3], menu->fB0[4], menu->fB0[5], menu->fB0[7],
        menu->fB0[8], menu->fB0[9], menu->fB0[10], menu->fB0[11], menu->fB0[12]
    });
    if (p->saved) {
        Type4 *profile = &online_session_state_pal;
        u8 *end;
        ++*(s32 *)&profile->region20.bytes[0x18];
        libc_strcpy(p->name, (char *)&profile->region20.bytes[0x17C]);
        p->name[15] = 0;
        end = (u8 *)p->name + 14;
        while (end > (u8 *)p->name && *end == ' ')
            *end-- = 0;
        create_game_menu_load_settings(p, p->values);
        mode(menu->fB0[5], 3);
    } else {
        Type4 *profile = &online_session_state_pal;
        char *player;
        s32 width;
        *(s32 *)&profile->region20.bytes[0x18] = 0;
        player = ((Service *)mp_session_pal)->player + 4;
        width = 19 - libc_strlen(text_get(0x1423));
        libc_sprintf((s8 *)p->name, (s8 *)text_get(0x1423), width, player);
        mode(menu->fB0[5], 4);
    }
    if (D_L00_00220B10) {
        methods(menu->fB0[3])->limit(menu->fB0[3], 2);
        palMenuListMethods(menu->fB0[28])->setValue(menu->fB0[28], 1);
        palMenuListMethods(menu->fB0[21])->setValue(menu->fB0[21], 1);
    }
    methods(menu->fB0[2])->setText(menu->fB0[2], p->name);
    create_game_menu_set_mode_options(p);
    create_game_menu_apply_map(p);
    create_game_menu_update_option_state(p);
    gui_element_set_visible(menu->f240 | 0x40, 0);
    gui_element_set_visible(menu->f240 | 0x36, 0);
    if (p->view.navigation.state == 0x12)
        p->view.navigation.state = 0x1B;
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(menu->fB0[1]);
    mp_unread_message_icon_set(menu->fB0[0]);
}
