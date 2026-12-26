#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
extern struct Context *mp_menu_manager;

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
    u8 pad48[0x44];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x38C - 0x244];
    s32 index;
} Menu;

struct Context {
    u8 pad00[0xD8];
    void *list;
    u8 padDC[0x118 - 0xDC];
    s32 next, mode;
};

typedef struct {
    u8 pad00[0x34];
    s32 *account;
    u8 pad38[4];
    u8 *profile;
    u8 pad40[0x20];
    void *object;
} Session;

extern s32 mp_clan_screen_check_forced_exit(Menu *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern void mp_screen_set_hint(void *, u32);
extern void mp_clan_screen_refresh_header(void *);
extern void mp_clan_screen_refresh_members(Menu *);
extern void mp_clan_screen_update_selected_member(Menu *);
extern void func_L00_00721758(void *);
extern s32 mp_screen_input_selected_widget(PalMultiplayerMenu *, s32);
/* This caller discards the sound result. The s32 prototype changes the session load at +0x1E0. */
extern void mp_menu_play_sound(s32);
extern void mp_player_details_set_player(void *, s32, u8);
extern s32 mp_channel_join_clan_chat(void *, s32, s32 *);
extern const char *text_get(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_clan_remove_member(u8 *, s32);
extern s32 mp_clan_refresh(u8 *, s32);

static inline void updateHint(Menu *s)
{
    if (s->base.f230 != -1) {
        PalMenuItem *item = s->base.fB0[s->base.f230];
        mp_screen_set_hint(s, ((Methods *)item->f58)->hint(item));
    } else {
        mp_screen_set_hint(s, 0xFFFFFFFF);
    }
}

/* Refresh the profile list and route the selected menu action. */
s32 mp_clan_screen_update(Menu *screen, s32 input)
{
    s32 request_status;
    s32 a, b, c;
    u8 *profile = ((Session *)mp_session)->profile;

    if (mp_clan_screen_check_forced_exit(screen)) return 1;
    a = ((Methods *)screen->base.fB0[3]->f58)->get90(screen->base.fB0[3]);
    b = ((Methods *)screen->base.fB0[3]->f58)->get8C(screen->base.fB0[3]);
    c = ((Methods *)screen->base.fB0[3]->f58)->get94(screen->base.fB0[3]);
    mp_menu_scrollbar_place(a, b, c, screen->base.f240 | 0x1B, screen->base.f240 | 0x1C, screen->base.f240 | 0x1A,
                      screen->base.f240 | 0x19, screen->base.f240 | 0x17);
    updateHint(screen);
    mp_clan_screen_refresh_header(screen);
    mp_clan_screen_refresh_members(screen);
    mp_clan_screen_update_selected_member(screen);
    func_L00_00721758(screen);
    if (mp_screen_input_selected_widget(&screen->base, input)) goto consumed;
    if (input == 7) {
        switch (screen->base.f230) {
        case 3:
            mp_menu_play_sound(5);
            if (screen->index >= 0) {
                mp_player_details_set_player(mp_menu_manager->list, screen->index, 1);
                mp_menu_manager->next = 29;
            }
            return 1;
        case 11:
            mp_menu_play_sound(58);
            mp_menu_manager->next = 6;
            return 1;
        case 10: {
            s32 id = *(s32 *)profile;
            if (id == -1) {
consumed:
                return 1;
            }
            mp_menu_play_sound(56);
            if (mp_channel_join_clan_chat(((Session *)mp_session)->object, id, &request_status))
                mp_menu_manager->next = 10;
            return 1;
        }
        case 12: {
            struct Context *ctx = mp_menu_manager;
            const char *title = text_get(0x1395);
            if (mp_menu_show_message_box(ctx, (s32)title, (s32)text_get(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                mp_clan_remove_member(((Session *)mp_session)->profile, *((Session *)mp_session)->account);
                mp_clan_refresh(((Session *)mp_session)->profile, 0);
                mp_menu_manager->mode = 7;
            }
            return 1;
        }
        }
    }
    if (input) mp_menu_play_sound(5);
    updateHint(screen);
    return 0;
}
