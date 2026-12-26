#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuListMethods base;
    u8 padAC[8];
    char *(*name)(PalMenuItem *);
    u8 padB8[0x30];
    void (*setText)(PalMenuItem *, char *);
    u8 padEC[8];
    char *(*getText)(PalMenuItem *);
} Methods;

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
} HintMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x20];
    u8 refresh;
    u8 pad265[3];
    s32 count;
    s32 ids[81];
    u8 refreshInvites;
    u8 pad3B1[7];
    s32 invites[83];
    s32 players[80];
    u8 pad644[0x11C4 - 0x644];
    u8 active[80];
    s32 keys[16];
    char names[80][15];
} Menu;

struct Context {
    u8 pad00[0x94];
    u8 *view;
    u8 pad98[0x80];
    s32 next;
};

typedef struct {
    u8 pad00[0x3C];
    u8 *profile;
    u8 pad40[0x1C];
    u8 *service;
} Session;

typedef struct {
    u8 pad00[0x18];
    s32 state;
    s32 id;
} Entry;

extern char mp_challenges_empty_name[], str_bring_it_on[], str_no_thanks[], str_i_challenge_you[];
extern s32 mp_challenges_screen_check_forced_exit(void);
extern void mp_challenges_sent_list_refresh(Menu *);
extern void mp_challenges_received_list_refresh(Menu *);
extern void mp_challenges_screen_refresh_list(Menu *);
extern s32 libc_strcmp(const char *, const char *);
extern s32 mp_screen_input_selected_widget_ntsc(PalMultiplayerMenu *, s32);
extern u8 *mp_clan_find_by_name(u8 *, char *);
extern s32 mp_clan_send_challenge(u8 *, s32, char *);
extern u8 *mp_player_lookup_find_by_id(u8 *, s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void create_game_menu_reset(u8 *);
extern s32 mp_clan_revoke_challenge(u8 *, s32);
extern s32 mp_clan_answer_challenge(u8 *, s32, s32, char *);
extern void mp_screen_set_hint(void *, u32);

static inline Methods *methods(PalMenuItem *p)
{
    return (Methods *)p->f58;
}

static inline void enable(PalMenuItem *p)
{
    if (p->f4 < 4)
        p->f58->f20(p, 4, 0);
}

static inline void disable(PalMenuItem *p)
{
    if (p->f4 >= 4)
        p->f58->f20(p, 3, 0);
}

/* Update the challenge menu and handle invitations, replies and player selection. */
s32 mp_challenges_screen_update(Menu *screen, s32 input)
{
    u8 *profile;
    char *name;
    Entry *entry;
    char title[256];
    struct Context *ctx;
    PalMenuItem *item;

    if (mp_challenges_screen_check_forced_exit()) return 1;
    mp_challenges_sent_list_refresh(screen);
    mp_challenges_received_list_refresh(screen);
    mp_challenges_screen_refresh_list(screen);
    profile = ((Session *)mp_session_pal)->profile;
    if (profile[0x30] && screen->count < 16) {
        enable(screen->menu.fB0[6]);
        if (libc_strcmp(methods(screen->menu.fB0[6])->getText(screen->menu.fB0[6]), mp_challenges_empty_name))
            enable(screen->menu.fB0[7]);
        else
            disable(screen->menu.fB0[7]);
    } else {
        methods(screen->menu.fB0[6])->setText(screen->menu.fB0[6], mp_challenges_empty_name);
        disable(screen->menu.fB0[6]);
        disable(screen->menu.fB0[7]);
    }
    if (mp_screen_input_selected_widget_ntsc(&screen->menu, input) == 1) return 1;
    if (input == 7) {
        if (screen->menu.f230 == 7) {
            name = methods(screen->menu.fB0[6])->getText(screen->menu.fB0[6]);
            if (libc_strcmp(name, mp_challenges_empty_name)) {
                entry = (Entry *)mp_clan_find_by_name(profile, name);
                if (entry && !entry->state && mp_clan_send_challenge(profile, entry->id, str_i_challenge_you))
                    screen->refresh = 1;
            }
            return 1;
        }
        if (screen->menu.f230 == 3) {
            s32 i = palMenuListMethods(screen->menu.fB0[3])->getValue(screen->menu.fB0[3]);
            s32 id = -1;
            if (i >= 0) id = screen->invites[i];
            if (id >= 0)
                mp_clan_answer_challenge(profile, id, 1, str_bring_it_on);
            screen->refreshInvites = 1;
            return 1;
        }
        if (screen->menu.f230 == 5) {
            s32 i = palMenuListMethods(screen->menu.fB0[5])->getValue(screen->menu.fB0[5]);
            s32 id = -1;
            if (i >= 0) id = screen->players[i];
            if (screen->active[i] == 1) {
                if (id >= 0) {
                    s32 key = screen->keys[i];
                    if (!mp_player_lookup_find_by_id(((Session *)mp_session_pal)->service, key)) {
                        libc_sprintf(title, text_get(0x3414), screen->names[i]);
                        ctx = mp_menu_manager;
                        mp_menu_show_message_box(ctx, (s32)title, (s32)text_get(0x3415), 4, 0, 0, 0, 0.6f);
                    } else {
                        create_game_menu_reset(mp_menu_manager->view);
                        mp_menu_manager->next = 12;
                    }
                }
            } else {
                libc_sprintf(title, text_get(0x3416), screen->names[i]);
                ctx = mp_menu_manager;
                mp_menu_show_message_box(ctx, (s32)title, (s32)text_get(0x3417), 4, 0, 0, 0, 0.6f);
            }
            return 1;
        }
    } else if (input == 8) {
        if (screen->menu.f230 == 1) {
            s32 i = palMenuListMethods(screen->menu.fB0[1])->getValue(screen->menu.fB0[1]);
            s32 id = -1;
            if (i >= 0) id = screen->ids[i];
            if (id >= 0) {
                mp_clan_revoke_challenge(profile, id);
                methods(screen->menu.fB0[6])->setText(screen->menu.fB0[6], methods(screen->menu.fB0[1])->name(screen->menu.fB0[1]));
            }
            screen->refresh = 1;
            return 1;
        }
        if (screen->menu.f230 == 3) {
            s32 i = palMenuListMethods(screen->menu.fB0[3])->getValue(screen->menu.fB0[3]);
            s32 id = -1;
            if (i >= 0) id = screen->invites[i];
            if (id >= 0)
                mp_clan_answer_challenge(profile, id, 3, str_no_thanks);
            screen->refreshInvites = 1;
            return 1;
        }
    }
    if (screen->menu.f230 != -1) {
        item = screen->menu.fB0[screen->menu.f230];
        mp_screen_set_hint(screen, ((HintMethods *)item->f58)->hint(item));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    return 0;
}
