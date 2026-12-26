#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
/* The pointed-to layout remains unclassified. */
extern void *mp_session;

typedef struct MenuScreen MultiplayerMenu;

extern struct Context *mp_menu_manager;

void func_L00_0071F2E0(MultiplayerMenu *menu);
void func_L00_0071FCE8(s32 menu);
void mp_screen_set_image(void *menu, s32 message, s32 mode, s32 flags, u32 extra);
s32 func_L00_00773AF8(u8 *state, s32 id, char *name, s32 mode, s32 arg4, s32 arg5, s32 arg6);

typedef struct Widget Widget;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(Widget *);
    u8 pad14[8];
    void (*f1C)(Widget *);
    void (*set_state)(Widget *, s32, s32);
} WidgetVtable;

struct Widget {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    WidgetVtable *vtable;
};

typedef struct {
    WidgetVtable base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(Widget *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(Widget *);
    u8 pad98[0xC];
    void (*setValue)(Widget *, s32);
    s32 (*getValue)(Widget *);
} MenuListMethods;

static inline MenuListMethods *palMenuListMethods(Widget *item)
{
    return (MenuListMethods *)item->vtable;
}

struct MenuScreen {
    u8 pad00[0xC];
    Widget *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    Widget *widgets[(0x230 - 0xB0) / 4];
    s32 focused_item;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 element_id_base;
};

void func_L00_0071F230(MultiplayerMenu *menu);
s32 func_L00_0071F750(MultiplayerMenu *menu, s32 index, s32 reason);

/* The byte member is an object-representation view of the existing opaque region. */
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(Type4) == 0x8B0) ? 1 : -1];
extern Type4 online_session_state;

typedef struct {
    u8 pad00[0x18];
    void (*input)(Widget *, s32);
    u8 pad1C[0xC];
    void (*label)(Widget *, const char *);
    u8 pad2C[0x18];
    u32 (*hint)(Widget *);
    void (*scale)(Widget *, f32, f32);
    u8 pad4C[0x40];
    s32 (*get8C)(Widget *);
    s32 (*get90)(Widget *);
    s32 (*get94)(Widget *);
    u8 pad98[0x40];
    s32 (*value)(Widget *);
    u8 padDC[0xC];
    void (*description)(Widget *, const char *);
} Methods;

typedef struct {
    MultiplayerMenu menu;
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
extern s32 mp_screen_input_selected_widget(MultiplayerMenu *, s32);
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
    s32 a = ((Methods *)s->menu.widgets[row]->vtable)->get90(s->menu.widgets[row]);
    s32 b = ((Methods *)s->menu.widgets[row]->vtable)->get8C(s->menu.widgets[row]);
    s32 c = ((Methods *)s->menu.widgets[row]->vtable)->get94(s->menu.widgets[row]);
    s32 t = s->menu.element_id_base;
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
    if (screen->menu.focused_item >= 0) {
        if (screen->menu.focused_item != 12) screen->previous_selection = screen->menu.focused_item;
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
    if (screen->menu.focused_item == 9) {
        screen->menu.widgets[14]->vtable->set_state(screen->menu.widgets[14], 1, 0);
        if (input == 7 || input == 3 || input == 4) {
            ((Methods *)screen->menu.widgets[9]->vtable)->input(screen->menu.widgets[9], input);
            online_session_state.f14 = ctx->mode = ((Methods *)screen->menu.widgets[9]->vtable)->value(screen->menu.widgets[9]);
            if (((Methods *)screen->menu.widgets[9]->vtable)->value(screen->menu.widgets[9]) == 1)
                online_session_state.region20.bytes[0x182 - 0x20] = 0;
            else if (((Methods *)screen->menu.widgets[9]->vtable)->value(screen->menu.widgets[9]) == 2)
                online_session_state.region20.bytes[0x182 - 0x20] = 1;
            return 1;
        }
    } else {
        screen->menu.widgets[14]->vtable->set_state(screen->menu.widgets[14], 2, 0);
    }
    if (mp_main_menu_buddy_list_input(screen, input)) {
        mp_menu_play_sound(0x75);
        return 1;
    }
    if (mp_screen_input_selected_widget(&screen->menu, input)) return 1;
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
        switch (screen->menu.focused_item) {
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
            u8 *profile = ((Session *)mp_session)->profile;

            mp_clan_refresh(profile, 0);
            if (profile[0x30]) ctx->next = 8;
            else if (*(s32 *)profile == -1) ctx->next = 7;
            else ctx->next = 5;
            mp_menu_play_sound(0x28);
            return 1;
        }
        case 12:
            index = palMenuListMethods(screen->menu.widgets[12])->getValue(screen->menu.widgets[12]);
            if (index != -1) {
                mp_player_details_set_player(ctx->list, screen->ids[index], 1);
                mp_menu_play_sound(0x2B);
                ctx->next = 0x1D;
            }
            return 1;
        }
    }
    if (screen->menu.focused_item != -1) {
        Widget *item = screen->menu.widgets[screen->menu.focused_item];
        mp_screen_set_hint(screen, ((Methods *)item->vtable)->hint(item));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    text = NULL;
    ((Methods *)screen->menu.widgets[2]->vtable)->label(screen->menu.widgets[2], text_get(0x10DA));
    ((Methods *)screen->menu.widgets[3]->vtable)->label(screen->menu.widgets[3], text_get(0xF82));
    ((Methods *)screen->menu.widgets[4]->vtable)->label(screen->menu.widgets[4], text_get(0xF65));
    ((Methods *)screen->menu.widgets[8]->vtable)->label(screen->menu.widgets[8], text_get(0x2421));
    switch (screen->menu.focused_item) {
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
        if (screen->menu.focused_item == 2 && language_setting[0] == 2)
            ((Methods *)screen->menu.widgets[10]->vtable)->scale(screen->menu.widgets[10], 0.9f, 0.9f);
        else
            ((Methods *)screen->menu.widgets[10]->vtable)->scale(screen->menu.widgets[10], 1.0f, 1.0f);
        ((Methods *)screen->menu.widgets[10]->vtable)->description(screen->menu.widgets[10], text);
    }
    return 0;
}
