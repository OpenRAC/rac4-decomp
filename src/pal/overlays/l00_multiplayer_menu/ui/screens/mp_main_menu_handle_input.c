#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x18];
    void (*input)(PalMenuItem *, s32);
    u8 pad1C[0xC];
    void (*label)(PalMenuItem *, const char *);
    u8 pad2C[0x18];
    u32 (*hint)(PalMenuItem *);
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[0x40];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
    u8 pad98[0x40];
    s32 (*value)(PalMenuItem *);
    u8 padDC[0xC];
    void (*description)(PalMenuItem *, const char *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x20];
    s32 selection, time, pending, previous_selection;
    u8 pad274[0x6E4 - 0x274];
    s32 count;
    s32 ids[64];
} Screen;

struct Context {
    u8 pad00[0x60];
    s32 mode;
    u8 pad64[0x30];
    u8 *screen;
    u8 pad98[0x40];
    void *list;
    u8 padDC[0x118 - 0xDC];
    s32 next;
};

typedef struct {
    u8 pad00[0x3C];
    u8 *profile;
} Session;

extern u8 language_setting[];
struct Context *mp_menu_manager = NULL;

extern void mp_main_menu_fill_buddy_list(Screen *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_main_menu_quick_join(Screen *);
extern s32 mp_main_menu_buddy_list_input(Screen *, s32);
extern s32 mp_screen_input_selected_widget_ntsc(PalMultiplayerMenu *, s32);
extern void mp_menu_play_sound(s32);
extern const char *text_get(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_choice_box(void *, s32, const u32 *, s32, s32, s32, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void create_game_menu_reset(u8 *);
extern s32 mp_lobby_create(void);
extern s32 mp_clan_refresh(u8 *, s32);
extern void mp_player_details_set_player(void *, s32, u8);
extern void mp_screen_set_hint(void *, u32);

static inline void refresh(Screen *s, s32 row, s32 first)
{
    s32 a = ((Methods *)s->menu.fB0[row]->f58)->get90(s->menu.fB0[row]);
    s32 b = ((Methods *)s->menu.fB0[row]->f58)->get8C(s->menu.fB0[row]);
    s32 c = ((Methods *)s->menu.fB0[row]->f58)->get94(s->menu.fB0[row]);
    s32 t = s->menu.f240;
    mp_menu_scrollbar_place(a, b, c, t | (first + 4), t | (first + 5), t | (first + 3), t | (first + 2), t | first);
}

/* Route menu actions and update the focus-specific help and description. */
s32 mp_main_menu_handle_input(Screen *screen, s32 input)
{
    struct Context *ctx = mp_menu_manager;
    s32 msg, index;
    const char *text;

    mp_main_menu_fill_buddy_list(screen);
    refresh(screen, 12, 3);
    if (mp_main_menu_quick_join(screen)) return 1;
    if (screen->menu.f230 >= 0) {
        if (screen->menu.f230 != 12) screen->previous_selection = screen->menu.f230;
        msg = 0x37;
        switch (screen->previous_selection) {
        case 2: msg = 0x38; break;
        case 3: msg = 0x39; break;
        case 4: msg = 0x3A; break;
        case 6: msg = 0x3E; break;
        case 7: msg = 0x3F; break;
        case 8: msg = 0x3B; break;
        case 9: msg = 0x40; break;
        case 5:
        case 12: msg = 0x3D; break;
        }
        mp_screen_set_image(screen, msg, 2, 0x15, 0xFFFFFFFF);
    }
    if (screen->menu.f230 == 9) {
        screen->menu.fB0[14]->f58->f20(screen->menu.fB0[14], 1, 0);
        if (input == 7 || input == 3 || input == 4) {
            ((Methods *)screen->menu.fB0[9]->f58)->input(screen->menu.fB0[9], input);
            online_session_state_pal.f14 = ctx->mode = ((Methods *)screen->menu.fB0[9]->f58)->value(screen->menu.fB0[9]);
            if (((Methods *)screen->menu.fB0[9]->f58)->value(screen->menu.fB0[9]) == 1)
                online_session_state_pal.region20.bytes[0x182 - 0x20] = 0;
            else if (((Methods *)screen->menu.fB0[9]->f58)->value(screen->menu.fB0[9]) == 2)
                online_session_state_pal.region20.bytes[0x182 - 0x20] = 1;
            return 1;
        }
    } else {
        screen->menu.fB0[14]->f58->f20(screen->menu.fB0[14], 2, 0);
    }
    if (mp_main_menu_buddy_list_input(screen, input)) {
        mp_menu_play_sound(0x75);
        return 1;
    }
    if (mp_screen_input_selected_widget_ntsc(&screen->menu, input)) return 1;
    if (input == 5) {
        const char *title;

        mp_menu_play_sound(7);
        title = text_get(0xF64);
        if (mp_menu_show_message_box(ctx, (s32)title, (s32)text_get(0x1031), 3, 0, 1, 0, 0.6f) == 1) {
            mp_menu_play_sound(0x23);
            ctx->next = 0x2A;
            return 1;
        }
        mp_menu_play_sound(8);
        return 1;
    }
    if (input == 7) {
        switch (screen->menu.f230) {
        case 2: {
            const char *options[6] = {
                text_get(0xFBF), text_get(0x2EA1), text_get(0x2EC7),
                text_get(0x2EC8), text_get(0x10E2), text_get(0x2EA2)
            };
            mp_menu_play_sound(0x7A);
            screen->selection = mp_menu_show_choice_box(ctx, (s32)text_get(0x342F), (const u32 *)options, 6, 0, 0, 0);
            mp_menu_play_sound(0x7B);
            if (screen->selection != -1) {
                screen->time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
                screen->pending = 1;
            }
            return 1;
        }
        case 3:
            mp_menu_play_sound(0x24);
            create_game_menu_reset(ctx->screen);
            ctx->next = 12;
            return 1;
        case 4:
            mp_menu_play_sound(0x7E);
            mp_menu_play_sound(0x25);
            ctx->next = 15;
            return 1;
        case 7:
            mp_menu_play_sound(0x2A);
            ctx->next = 0x24;
            return 1;
        case 8:
            mp_menu_play_sound(0x7F);
            if (mp_lobby_create()) {
                ctx->next = 0x1C;
            } else {
                const char *title = text_get(0x2EDE);
                mp_menu_show_message_box(ctx, (s32)title, (s32)text_get(0x2EDD), 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 5:
            mp_menu_play_sound(0x29);
            ctx->next = 3;
            return 1;
        case 6: {
            u8 *profile = ((Session *)mp_session_pal)->profile;

            mp_clan_refresh(profile, 0);
            if (profile[0x30]) ctx->next = 8;
            else if (*(s32 *)profile == -1) ctx->next = 7;
            else ctx->next = 5;
            mp_menu_play_sound(0x28);
            return 1;
        }
        case 12:
            index = palMenuListMethods(screen->menu.fB0[12])->getValue(screen->menu.fB0[12]);
            if (index != -1) {
                mp_player_details_set_player(ctx->list, screen->ids[index], 1);
                mp_menu_play_sound(0x2B);
                ctx->next = 0x1D;
            }
            return 1;
        }
    }
    if (screen->menu.f230 != -1) {
        PalMenuItem *item = screen->menu.fB0[screen->menu.f230];
        mp_screen_set_hint(screen, ((Methods *)item->f58)->hint(item));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    text = NULL;
    ((Methods *)screen->menu.fB0[2]->f58)->label(screen->menu.fB0[2], text_get(0x10DA));
    ((Methods *)screen->menu.fB0[3]->f58)->label(screen->menu.fB0[3], text_get(0xF82));
    ((Methods *)screen->menu.fB0[4]->f58)->label(screen->menu.fB0[4], text_get(0xF65));
    ((Methods *)screen->menu.fB0[8]->f58)->label(screen->menu.fB0[8], text_get(0x2421));
    switch (screen->menu.f230) {
    case 2: text = text_get(0x3269); break;
    case 4: text = text_get(0x10DD); break;
    case 8: text = text_get(0x305D); break;
    case 7: text = text_get(0x10E1); break;
    case 6: text = text_get(0x10E0); break;
    case 3: text = text_get(0x11F0); break;
    case 9: text = text_get(0x3520); break;
    case 5:
    case 12: text = text_get(0x10DF); break;
    }
    if (text) {
        if (screen->menu.f230 == 2 && language_setting[0] == 2)
            ((Methods *)screen->menu.fB0[10]->f58)->scale(screen->menu.fB0[10], 0.9f, 0.9f);
        else
            ((Methods *)screen->menu.fB0[10]->f58)->scale(screen->menu.fB0[10], 1.0f, 1.0f);
        ((Methods *)screen->menu.fB0[10]->f58)->description(screen->menu.fB0[10], text);
    }
    return 0;
}
