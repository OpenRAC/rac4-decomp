#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
    u8 pad48[0x44];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
    u8 pad98[0x10];
    s32 (*selected)(PalMenuItem *);
    u8 padAC[8];
    const char *(*name)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x268 - 0x244];
    s32 count;
    s32 ids[64];
    u8 pad36C[8];
    s32 choices[64];
} Menu;

typedef struct {
    u8 pad00[0x5C];
    u8 *service;
} Session;

typedef struct {
    u8 pad00[0x18];
    s32 id;
} Entry;

extern char mp_clan_invite_blank_text[];
extern void mp_clan_invite_screen_refresh_sent(Menu *);
extern void mp_clan_invite_screen_refresh_candidates(Menu *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_clan_invite_screen_check_forced_exit(void *);
extern s32 mp_clan_invite_screen_navigate(Menu *, s32);
extern s32 mp_screen_input_selected_widget_ntsc(PalMultiplayerMenu *, s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_clan_invite_screen_cancel_invite(u8 *, s32);
extern s32 mp_menu_play_sound(s32);
extern u32 libc_strlen(const char *);
extern u8 *mp_player_lookup_account_by_name(u8 *, char *);
extern s32 mp_clan_invite_player(Menu *, s32);
extern void mp_screen_set_hint(void *, u32);

static inline void refresh(Menu *s, s32 row, s32 first)
{
    s32 a = ((Methods *)s->menu.fB0[row]->f58)->get90(s->menu.fB0[row]);
    s32 b = ((Methods *)s->menu.fB0[row]->f58)->get8C(s->menu.fB0[row]);
    s32 c = ((Methods *)s->menu.fB0[row]->f58)->get94(s->menu.fB0[row]);
    s32 t = s->menu.f240;
    mp_menu_scrollbar_place(a, b, c, t | (first + 4), t | (first + 5), t | (first + 3), t | (first + 2), t | first);
}

static inline u32 lookup(u8 *service, char *name, s32 *id)
{
    Entry *entry = (Entry *)mp_player_lookup_account_by_name(service, name);
    u32 valid;
    if (entry) *id = entry->id;
    valid = 0;
    if (entry) valid = (u32)~entry->id >> 31;
    return valid;
}

/* Handles the invitation screen: in the sent list a confirmed entry is canceled, and in the
   player list the chosen player is invited, where the first row asks for a name to search.
   Returns 1 when the input is consumed. */
s32 mp_clan_invite_screen_update(Menu *s, s32 input)
{
    u8 *service = ((Session *)mp_session_pal)->service;
    s32 index, id;

    mp_clan_invite_screen_refresh_sent(s);
    mp_clan_invite_screen_refresh_candidates(s);
    refresh(s, 5, 6);
    refresh(s, 4, 0x17);
    if (mp_clan_invite_screen_check_forced_exit(s)) return 1;
    if (mp_clan_invite_screen_navigate(s, input)) return 1;
    if (mp_screen_input_selected_widget_ntsc(&s->menu, input)) goto consumed;
    if (input == 7) {
        switch (s->menu.f230) {
        case 4: {
            char question[256];
            const char *format;
            index = ((Methods *)s->menu.fB0[4]->f58)->selected(s->menu.fB0[4]);
            if (index >= 0) {
                id = s->ids[index];
                if (id < 0) return 1;
                format = text_get(0x1B76);
                libc_sprintf(question, format, ((Methods *)s->menu.fB0[4]->f58)->name(s->menu.fB0[4]));
                if (mp_menu_show_message_box(mp_menu_manager, (s32)question, (s32)mp_clan_invite_blank_text, 3, 0, 0, 0, 0.6f) == 1)
                    mp_clan_invite_screen_cancel_invite((u8 *)s, id);
            }
            return 1;
        }
        case 5:
            mp_menu_play_sound(0xAD);
            index = ((Methods *)s->menu.fB0[5]->f58)->selected(s->menu.fB0[5]);
            if (index < 0) return 1;
            if (index == 0) {
                char name[16];
                char message[240];
                struct Context *menu = mp_menu_manager;
                name[0] = 0;
                if (mp_menu_show_text_entry(menu, mp_clan_invite_blank_text, name, 0, 15, 0, 0, NULL, 1) == 2) return 1;
                if (libc_strlen(name)) {
                    s32 found;
                    if ((u8)lookup(service, name, &found)) {
                        mp_clan_invite_player(s, found);
                    } else {
                        struct Context *ctx;
                        libc_sprintf(message, text_get(0x1175), name);
                        ctx = mp_menu_manager;
                        mp_menu_show_message_box(ctx, (s32)text_get(0xFDE), (s32)message, 4, 0, 0, 0, 0.6f);
                    }
                }
            } else {
                s32 id = s->choices[index];
                if (id >= 0) mp_clan_invite_player(s, id);
            }
consumed:
            return 1;
        }
    }
    if (s->menu.f230 != -1) {
        PalMenuItem *item = s->menu.fB0[s->menu.f230];
        mp_screen_set_hint(s, ((Methods *)item->f58)->hint(item));
    } else {
        mp_screen_set_hint(s, 0xFFFFFFFF);
    }
    return 0;
}
