/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct LobbyScreen MultiplayerMenu;



typedef struct Widget Widget;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(Widget *);
    u8 pad14[8];
    void (*f1C)(Widget *);
    void (*set_state)(Widget *, s32, s32);
} WidgetVtbl;

struct Widget {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    WidgetVtbl *vtable;
};

typedef struct {
    WidgetVtbl base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(Widget *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(Widget *);
    u8 pad98[0xC];
    void (*setValue)(Widget *, s32);
    s32 (*getValue)(Widget *);
} PalMenuListMethods;

static inline PalMenuListMethods *palMenuListMethods(Widget *item)
{
    return (PalMenuListMethods *)item->vtable;
}

struct LobbyScreen {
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

s32 mp_screen_set_selection(MultiplayerMenu *menu, s32 index, s32 reason);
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
typedef struct OnlineSessionState {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 client_index, f14;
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
} OnlineSessionState;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(OnlineSessionState) == 0x8B0) ? 1 : -1];
extern OnlineSessionState online_session_state;

typedef struct {
    WidgetVtbl base;
    s32 (*setState)(Widget *, s32, s32);
    void (*label)(Widget *, const char *);
    u8 pad2C[0x64 - 0x2C];
    s32 (*color)(Widget *, u32);
    u8 pad68[0xE8 - 0x68];
    void (*text)(Widget *, const char *);
    u8 padEC[0x110 - 0xEC];
    void (*icon)(Widget *, s32);
    u8 pad114[0xC];
    f32 (*scale)(Widget *);
} Methods;

typedef struct Obj {
    MultiplayerMenu menu;
    u8 pad244[0x24];
    u8 selectLocal;
    u8 pad269[7];
    s32 slots[10];
} Obj;

typedef struct {
    char names[10][16];
    u8 padA0[0xFA - 0xA0];
    u8 teams[10], ids[10], state[10];
    u8 pad118[0xC];
    f32 score[10];
    u8 pad14C[0x1AC - 0x14C];
    u16 flags;
} Roster;

extern Roster *match_setup_l00;
extern s32 mp_lobby_roster_widget_ids[];
extern char mp_lobby_screen_empty_label[], mp_lobby_roster_ellipsis[], mp_lobby_roster_ellipsis_reserve[], mp_lobby_roster_tagged_ellipsis[], mp_lobby_roster_tagged_ellipsis_reserve[], mp_lobby_roster_count_format[];
extern const char *func_L00_005C9F50(s32);
extern char *libc_strcpy(char *, const char *);
extern void *libc_memset(void *, s32, u32);
extern s32 libc_strlen(const char *);
extern char *libc_strcat(char *, const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern s32 libc_strcmp(const char *, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern f32 gui_element_get_width_level(s32);
extern s32 text_fit_length(s32, s32, s32, f32);
extern s32 mp_skill_level(f32);
extern s32 voice_player_is_talking(u32);
extern u32 func_L00_005BD140(u32, u32, f32);
extern u32 func_L00_006201F8(s32, s32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 func_L00_0069D028(s32, s32);
extern s32 mp_screen_validate_selection(MultiplayerMenu *);

/* Rebuilds the ten roster rows from the lobby roster (name, rank icon, talk icon, ready icon and
   team color), keeping the selected player selected where possible. */
void mp_lobby_menu_refresh_roster(Obj *page)
{
    u8 selected_name[80];
    char text[80];
    s32 count, i;

    if (!match_setup_l00) return;
    ((Methods *)page->menu.widgets[6]->vtable)->text(page->menu.widgets[6], func_L00_005C9F50(0x1005));
    if (online_session_state.pad22C[0x250 - 0x22C] && !match_setup_l00->state[0])
        match_setup_l00->state[0] = 6;
    selected_name[0] = 0;
    if (page->menu.focused_item >= 10 && page->menu.focused_item < 20)
        libc_strcpy((char *)selected_name, (char *)page->menu.widgets[page->menu.focused_item] + 0x18);
    count = 0;
    for (i = 0; i < 10; i++) {
        if (match_setup_l00->ids[i] != 0xFF) {
            s32 is_local, width, length, fit, j, icon;
            char *name;
            f32 scale;
            const char *suffix, *reserve;

            s32 (*slots)[10] = &page->slots;
            (*slots)[count] = i;
            is_local = online_session_state.client_index == match_setup_l00->ids[i];
            if (page->menu.focused_item == -1 && is_local) mp_screen_set_selection(&page->menu, count + 10, 0);
            name = match_setup_l00->names[i];
            libc_memset(text, 0, sizeof(text));
            length = libc_strlen(name);
            suffix = mp_lobby_roster_ellipsis;
            reserve = mp_lobby_roster_ellipsis_reserve;
            if (length >= 2 && (u8)name[length - 2] == '~' && (u8)name[length - 1] == '2') {
                suffix = mp_lobby_roster_tagged_ellipsis;
                reserve = mp_lobby_roster_tagged_ellipsis_reserve;
            }
            width = (s32)(gui_element_get_width_level(page->menu.element_id_base | mp_lobby_roster_widget_ids[i]) * 512.0f);
            scale = ((Methods *)page->menu.widgets[count + 10]->vtable)->scale(page->menu.widgets[count + 10]);
            fit = text_fit_length((s32)name, (s32)(width * 0.95f), (s32)reserve, scale);
            libc_strncpy(text, name, fit);
            if (fit < length) libc_strcat(text, suffix);
            if (selected_name[0] && libc_strcmp((char *)selected_name, text) == 0)
                mp_screen_set_selection(&page->menu, count + 10, 0);
            ((Methods *)page->menu.widgets[count + 10]->vtable)->label(page->menu.widgets[count + 10], text);
            ((Methods *)page->menu.widgets[count + 10]->vtable)->setState(page->menu.widgets[count + 10], 4, 0);
            for (j = 0; j < 10; j++) {
                if (match_setup_l00->ids[i] == match_setup_l00->ids[j]) break;
            }
            icon = mp_skill_level(match_setup_l00->score[i]) + 0x7570;
            if (icon <= 0x7570) icon = 0x7571;
            page->menu.widgets[count + 20]->vtable->set_state(page->menu.widgets[count + 20], 2, 0);
            ((Methods *)page->menu.widgets[count + 20]->vtable)->icon(page->menu.widgets[count + 20], icon);
            ((Methods *)page->menu.widgets[count + 20]->vtable)->color(page->menu.widgets[count + 20], 0x70B6AB9E);
            if (i == j && (match_setup_l00->flags >> match_setup_l00->ids[i]) & 1) {
                ((Methods *)page->menu.widgets[count + 30]->vtable)->setState(page->menu.widgets[count + 30], 2, 0);
                if (voice_player_is_talking(match_setup_l00->ids[i]))
                    ((Methods *)page->menu.widgets[count + 30]->vtable)->color(page->menu.widgets[count + 30], 0x706EC8FF);
                else
                    ((Methods *)page->menu.widgets[count + 30]->vtable)->color(page->menu.widgets[count + 30], 0x386EC8FF);
            } else {
                ((Methods *)page->menu.widgets[count + 30]->vtable)->setState(page->menu.widgets[count + 30], 1, 0);
            }
            if (match_setup_l00->state[i] >= 6) {
                ((Methods *)page->menu.widgets[count + 40]->vtable)->icon(page->menu.widgets[count + 40], 0x756E);
                ((Methods *)page->menu.widgets[count + 40]->vtable)->color(page->menu.widgets[count + 40], 0x8000A000);
                page->menu.widgets[count + 40]->vtable->set_state(page->menu.widgets[count + 40], 2, 0);
            } else {
                page->menu.widgets[count + 40]->vtable->set_state(page->menu.widgets[count + 40], 1, 0);
            }
            if (is_local) {
                ((Methods *)page->menu.widgets[count + 10]->vtable)->color(page->menu.widgets[count + 10],
                    func_L00_005BD140(0x80D6CBBE, 0x8008B004, 0.4f));
                if (page->selectLocal) {
                    mp_screen_set_selection(&page->menu, count + 10, 0);
                    page->selectLocal = 0;
                }
            } else {
                ((Methods *)page->menu.widgets[count + 10]->vtable)->color(page->menu.widgets[count + 10], 0x80D6CBBE);
            }
            gui_element_set_color_level(page->menu.element_id_base | mp_lobby_roster_widget_ids[count], func_L00_006201F8(match_setup_l00->teams[i], 0));
            func_L00_0069D028(page->menu.element_id_base | mp_lobby_roster_widget_ids[count], 1);
            count++;
        } else if (online_session_state.pad22C[0x250 - 0x22C]) {
            match_setup_l00->state[i] = 0;
        }
    }
    libc_sprintf(text, mp_lobby_roster_count_format, count, 10);
    ((Methods *)page->menu.widgets[7]->vtable)->text(page->menu.widgets[7], mp_lobby_screen_empty_label);
    if (page->menu.focused_item >= count + 10 && page->menu.focused_item < 20) {
        mp_screen_set_selection(&page->menu, count + 9, 0);
        mp_screen_validate_selection(&page->menu);
    }
    for (; count < 10; count++) {
        func_L00_0069D028(page->menu.element_id_base | mp_lobby_roster_widget_ids[count], 0);
        ((Methods *)page->menu.widgets[count + 10]->vtable)->label(page->menu.widgets[count + 10], mp_lobby_screen_empty_label);
        ((Methods *)page->menu.widgets[count + 10]->vtable)->setState(page->menu.widgets[count + 10], 1, 0);
        ((Methods *)page->menu.widgets[count + 20]->vtable)->setState(page->menu.widgets[count + 20], 1, 0);
        ((Methods *)page->menu.widgets[count + 30]->vtable)->setState(page->menu.widgets[count + 30], 1, 0);
        ((Methods *)page->menu.widgets[count + 40]->vtable)->setState(page->menu.widgets[count + 40], 1, 0);
        *(s32 *)((u8 *)page->slots + 4 * count) = -1;
    }
}

