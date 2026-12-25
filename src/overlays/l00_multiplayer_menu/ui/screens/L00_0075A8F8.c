/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type1 MultiplayerMenu;



typedef struct PalMenuItem PalMenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(PalMenuItem *);
    u8 pad14[8];
    void (*f1C)(PalMenuItem *);
    void (*f20)(PalMenuItem *, s32, s32);
} PalMenuItemMethods;

struct PalMenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    PalMenuItemMethods *f58;
};

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(PalMenuItem *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(PalMenuItem *);
    u8 pad98[0xC];
    void (*setValue)(PalMenuItem *, s32);
    s32 (*getValue)(PalMenuItem *);
} PalMenuListMethods;

static inline PalMenuListMethods *palMenuListMethods(PalMenuItem *item)
{
    return (PalMenuListMethods *)item->f58;
}

struct Type1 {
    u8 pad00[0xC];
    PalMenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    PalMenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 f240;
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
    PalMenuItemMethods base;
    s32 (*setState)(PalMenuItem *, s32, s32);
    void (*label)(PalMenuItem *, const char *);
    u8 pad2C[0x64 - 0x2C];
    s32 (*color)(PalMenuItem *, u32);
    u8 pad68[0xE8 - 0x68];
    void (*text)(PalMenuItem *, const char *);
    u8 padEC[0x110 - 0xEC];
    void (*icon)(PalMenuItem *, s32);
    u8 pad114[0xC];
    f32 (*scale)(PalMenuItem *);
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
extern s32 D_L00_004EE590[];
extern char D_00221620[], D_00221630[], D_00221638[], D_00221640[], D_00221648[], D_00221650[];
extern const char *func_L00_005C9F50(s32);
extern char *libc_strcpy(char *, const char *);
extern void *libc_memset(void *, s32, u32);
extern s32 libc_strlen(const char *);
extern char *func_0011A5D0(char *, const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern s32 libc_strcmp(const char *, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern f32 func_L00_0069C148(s32);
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
void func_L00_0075A8F8(Obj *page)
{
    u8 selected_name[80];
    char text[80];
    s32 count, i;

    if (!match_setup_l00) return;
    ((Methods *)page->menu.fB0[6]->f58)->text(page->menu.fB0[6], func_L00_005C9F50(0x1005));
    if (online_session_state.pad22C[0x250 - 0x22C] && !match_setup_l00->state[0])
        match_setup_l00->state[0] = 6;
    selected_name[0] = 0;
    if (page->menu.f230 >= 10 && page->menu.f230 < 20)
        libc_strcpy((char *)selected_name, (char *)page->menu.fB0[page->menu.f230] + 0x18);
    count = 0;
    for (i = 0; i < 10; i++) {
        if (match_setup_l00->ids[i] != 0xFF) {
            s32 is_local, width, length, fit, j, icon;
            char *name;
            f32 scale;
            const char *suffix, *reserve;

            s32 (*slots)[10] = &page->slots;
            (*slots)[count] = i;
            is_local = online_session_state.f10 == match_setup_l00->ids[i];
            if (page->menu.f230 == -1 && is_local) mp_screen_set_selection(&page->menu, count + 10, 0);
            name = match_setup_l00->names[i];
            libc_memset(text, 0, sizeof(text));
            length = libc_strlen(name);
            suffix = D_00221630;
            reserve = D_00221638;
            if (length >= 2 && (u8)name[length - 2] == '~' && (u8)name[length - 1] == '2') {
                suffix = D_00221640;
                reserve = D_00221648;
            }
            width = (s32)(func_L00_0069C148(page->menu.f240 | D_L00_004EE590[i]) * 512.0f);
            scale = ((Methods *)page->menu.fB0[count + 10]->f58)->scale(page->menu.fB0[count + 10]);
            fit = text_fit_length((s32)name, (s32)(width * 0.95f), (s32)reserve, scale);
            libc_strncpy(text, name, fit);
            if (fit < length) func_0011A5D0(text, suffix);
            if (selected_name[0] && libc_strcmp((char *)selected_name, text) == 0)
                mp_screen_set_selection(&page->menu, count + 10, 0);
            ((Methods *)page->menu.fB0[count + 10]->f58)->label(page->menu.fB0[count + 10], text);
            ((Methods *)page->menu.fB0[count + 10]->f58)->setState(page->menu.fB0[count + 10], 4, 0);
            for (j = 0; j < 10; j++) {
                if (match_setup_l00->ids[i] == match_setup_l00->ids[j]) break;
            }
            icon = mp_skill_level(match_setup_l00->score[i]) + 0x7570;
            if (icon <= 0x7570) icon = 0x7571;
            page->menu.fB0[count + 20]->f58->f20(page->menu.fB0[count + 20], 2, 0);
            ((Methods *)page->menu.fB0[count + 20]->f58)->icon(page->menu.fB0[count + 20], icon);
            ((Methods *)page->menu.fB0[count + 20]->f58)->color(page->menu.fB0[count + 20], 0x70B6AB9E);
            if (i == j && (match_setup_l00->flags >> match_setup_l00->ids[i]) & 1) {
                ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 2, 0);
                if (voice_player_is_talking(match_setup_l00->ids[i]))
                    ((Methods *)page->menu.fB0[count + 30]->f58)->color(page->menu.fB0[count + 30], 0x706EC8FF);
                else
                    ((Methods *)page->menu.fB0[count + 30]->f58)->color(page->menu.fB0[count + 30], 0x386EC8FF);
            } else {
                ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 1, 0);
            }
            if (match_setup_l00->state[i] >= 6) {
                ((Methods *)page->menu.fB0[count + 40]->f58)->icon(page->menu.fB0[count + 40], 0x756E);
                ((Methods *)page->menu.fB0[count + 40]->f58)->color(page->menu.fB0[count + 40], 0x8000A000);
                page->menu.fB0[count + 40]->f58->f20(page->menu.fB0[count + 40], 2, 0);
            } else {
                page->menu.fB0[count + 40]->f58->f20(page->menu.fB0[count + 40], 1, 0);
            }
            if (is_local) {
                ((Methods *)page->menu.fB0[count + 10]->f58)->color(page->menu.fB0[count + 10],
                    func_L00_005BD140(0x80D6CBBE, 0x8008B004, 0.4f));
                if (page->selectLocal) {
                    mp_screen_set_selection(&page->menu, count + 10, 0);
                    page->selectLocal = 0;
                }
            } else {
                ((Methods *)page->menu.fB0[count + 10]->f58)->color(page->menu.fB0[count + 10], 0x80D6CBBE);
            }
            gui_element_set_color_level(page->menu.f240 | D_L00_004EE590[count], func_L00_006201F8(match_setup_l00->teams[i], 0));
            func_L00_0069D028(page->menu.f240 | D_L00_004EE590[count], 1);
            count++;
        } else if (online_session_state.pad22C[0x250 - 0x22C]) {
            match_setup_l00->state[i] = 0;
        }
    }
    libc_sprintf(text, D_00221650, count, 10);
    ((Methods *)page->menu.fB0[7]->f58)->text(page->menu.fB0[7], D_00221620);
    if (page->menu.f230 >= count + 10 && page->menu.f230 < 20) {
        mp_screen_set_selection(&page->menu, count + 9, 0);
        mp_screen_validate_selection(&page->menu);
    }
    for (; count < 10; count++) {
        func_L00_0069D028(page->menu.f240 | D_L00_004EE590[count], 0);
        ((Methods *)page->menu.fB0[count + 10]->f58)->label(page->menu.fB0[count + 10], D_00221620);
        ((Methods *)page->menu.fB0[count + 10]->f58)->setState(page->menu.fB0[count + 10], 1, 0);
        ((Methods *)page->menu.fB0[count + 20]->f58)->setState(page->menu.fB0[count + 20], 1, 0);
        ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 1, 0);
        ((Methods *)page->menu.fB0[count + 40]->f58)->setState(page->menu.fB0[count + 40], 1, 0);
        *(s32 *)((u8 *)page->slots + 4 * count) = -1;
    }
}

