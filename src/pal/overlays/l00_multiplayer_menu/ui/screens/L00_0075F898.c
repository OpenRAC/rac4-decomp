#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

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
    PalMultiplayerMenu menu;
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

extern Roster *D_L00_0021E070;
extern s32 D_L00_004EEAA0[];
extern char D_002216E0[], D_002216F0[], D_002216F8[], D_00221700[], D_00221708[], D_00221710[];
extern const char *func_0045E850(s32);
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
extern u32 func_00454480(u32, u32, f32);
extern u32 func_00499650(s32, s32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 func_00506000(s32, s32);
extern s32 mp_screen_validate_selection(PalMultiplayerMenu *);

/* Rebuilds the ten roster rows from the lobby roster (name, rank icon, talk icon, ready icon and
   team color), keeping the selected player selected where possible. */
void func_L00_0075F898(Obj *page)
{
    u8 selected_name[80];
    char text[80];
    s32 count, i;

    if (!D_L00_0021E070) return;
    ((Methods *)page->menu.fB0[6]->f58)->text(page->menu.fB0[6], func_0045E850(0x1005));
    if (D_001721E0.pad22C[0x250 - 0x22C] && !D_L00_0021E070->state[0])
        D_L00_0021E070->state[0] = 6;
    selected_name[0] = 0;
    if (page->menu.f230 >= 10 && page->menu.f230 < 20)
        libc_strcpy((char *)selected_name, (char *)page->menu.fB0[page->menu.f230] + 0x18);
    count = 0;
    for (i = 0; i < 10; i++) {
        if (D_L00_0021E070->ids[i] != 0xFF) {
            s32 is_local, width, length, fit, j, icon;
            char *name;
            f32 scale;
            const char *suffix, *reserve;

            s32 (*slots)[10] = &page->slots;
            (*slots)[count] = i;
            is_local = D_001721E0.f10 == D_L00_0021E070->ids[i];
            if (page->menu.f230 == -1 && is_local) func_L00_0071F750(&page->menu, count + 10, 0);
            name = D_L00_0021E070->names[i];
            libc_memset(text, 0, sizeof(text));
            length = libc_strlen(name);
            suffix = D_002216F0;
            reserve = D_002216F8;
            if (length >= 2 && (u8)name[length - 2] == '~' && (u8)name[length - 1] == '2') {
                suffix = D_00221700;
                reserve = D_00221708;
            }
            width = (s32)(func_L00_0069C148(page->menu.f240 | D_L00_004EEAA0[i]) * 512.0f);
            scale = ((Methods *)page->menu.fB0[count + 10]->f58)->scale(page->menu.fB0[count + 10]);
            fit = text_fit_length((s32)name, (s32)(width * 0.95f), (s32)reserve, scale);
            libc_strncpy(text, name, fit);
            if (fit < length) func_0011A5D0(text, suffix);
            if (selected_name[0] && libc_strcmp((char *)selected_name, text) == 0)
                func_L00_0071F750(&page->menu, count + 10, 0);
            ((Methods *)page->menu.fB0[count + 10]->f58)->label(page->menu.fB0[count + 10], text);
            ((Methods *)page->menu.fB0[count + 10]->f58)->setState(page->menu.fB0[count + 10], 4, 0);
            for (j = 0; j < 10; j++) {
                if (D_L00_0021E070->ids[i] == D_L00_0021E070->ids[j]) break;
            }
            icon = mp_skill_level(D_L00_0021E070->score[i]) + 0x7570;
            if (icon <= 0x7570) icon = 0x7571;
            page->menu.fB0[count + 20]->f58->f20(page->menu.fB0[count + 20], 2, 0);
            ((Methods *)page->menu.fB0[count + 20]->f58)->icon(page->menu.fB0[count + 20], icon);
            ((Methods *)page->menu.fB0[count + 20]->f58)->color(page->menu.fB0[count + 20], 0x70B6AB9E);
            if (i == j && (D_L00_0021E070->flags >> D_L00_0021E070->ids[i]) & 1) {
                ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 2, 0);
                if (voice_player_is_talking(D_L00_0021E070->ids[i]))
                    ((Methods *)page->menu.fB0[count + 30]->f58)->color(page->menu.fB0[count + 30], 0x706EC8FF);
                else
                    ((Methods *)page->menu.fB0[count + 30]->f58)->color(page->menu.fB0[count + 30], 0x386EC8FF);
            } else {
                ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 1, 0);
            }
            if (D_L00_0021E070->state[i] >= 6) {
                ((Methods *)page->menu.fB0[count + 40]->f58)->icon(page->menu.fB0[count + 40], 0x756E);
                ((Methods *)page->menu.fB0[count + 40]->f58)->color(page->menu.fB0[count + 40], 0x8000A000);
                page->menu.fB0[count + 40]->f58->f20(page->menu.fB0[count + 40], 2, 0);
            } else {
                page->menu.fB0[count + 40]->f58->f20(page->menu.fB0[count + 40], 1, 0);
            }
            if (is_local) {
                ((Methods *)page->menu.fB0[count + 10]->f58)->color(page->menu.fB0[count + 10],
                    func_00454480(0x80D6CBBE, 0x8008B004, 0.4f));
                if (page->selectLocal) {
                    func_L00_0071F750(&page->menu, count + 10, 0);
                    page->selectLocal = 0;
                }
            } else {
                ((Methods *)page->menu.fB0[count + 10]->f58)->color(page->menu.fB0[count + 10], 0x80D6CBBE);
            }
            gui_element_set_color_level(page->menu.f240 | D_L00_004EEAA0[count], func_00499650(D_L00_0021E070->teams[i], 0));
            func_00506000(page->menu.f240 | D_L00_004EEAA0[count], 1);
            count++;
        } else if (D_001721E0.pad22C[0x250 - 0x22C]) {
            D_L00_0021E070->state[i] = 0;
        }
    }
    libc_sprintf(text, D_00221710, count, 10);
    ((Methods *)page->menu.fB0[7]->f58)->text(page->menu.fB0[7], D_002216E0);
    if (page->menu.f230 >= count + 10 && page->menu.f230 < 20) {
        func_L00_0071F750(&page->menu, count + 9, 0);
        mp_screen_validate_selection(&page->menu);
    }
    for (; count < 10; count++) {
        func_00506000(page->menu.f240 | D_L00_004EEAA0[count], 0);
        ((Methods *)page->menu.fB0[count + 10]->f58)->label(page->menu.fB0[count + 10], D_002216E0);
        ((Methods *)page->menu.fB0[count + 10]->f58)->setState(page->menu.fB0[count + 10], 1, 0);
        ((Methods *)page->menu.fB0[count + 20]->f58)->setState(page->menu.fB0[count + 20], 1, 0);
        ((Methods *)page->menu.fB0[count + 30]->f58)->setState(page->menu.fB0[count + 30], 1, 0);
        ((Methods *)page->menu.fB0[count + 40]->f58)->setState(page->menu.fB0[count + 40], 1, 0);
        *(s32 *)((u8 *)page->slots + 4 * count) = -1;
    }
}
