#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/profile_001721E0.h"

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
extern char *func_0011A9EC(char *, const char *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011AB04(const char *);
extern char *func_0011A5D0(char *, const char *);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern f32 func_L00_0069C148(s32);
extern s32 func_L00_007646F0(s32, s32, s32, f32);
extern s32 func_L00_00780C80(f32);
extern s32 func_00162868(u32);
extern u32 func_00454480(u32, u32, f32);
extern u32 func_00499650(s32, s32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_00506000(s32, s32);
extern s32 func_L00_0071B9B0(PalMultiplayerMenu *);

/* Rebuild the ten roster rows, retaining the selected name where possible. */
void func_L00_0075F898(Obj *s)
{
    u8 selected[80];
    char text[80];
    s32 count, i;

    if (!D_L00_0021E070) return;
    ((Methods *)s->menu.fB0[6]->f58)->text(s->menu.fB0[6], func_0045E850(0x1005));
    if (D_001721E0.pad22C[0x250 - 0x22C] && !D_L00_0021E070->state[0])
        D_L00_0021E070->state[0] = 6;
    selected[0] = 0;
    if (s->menu.f230 >= 10 && s->menu.f230 < 20)
        func_0011A9EC((char *)selected, (char *)s->menu.fB0[s->menu.f230] + 0x18);
    count = 0;
    for (i = 0; i < 10; i++) {
        if (D_L00_0021E070->ids[i] != 0xFF) {
            s32 local, width, length, fit, j, icon;
            char *name;
            f32 scale;
            const char *suffix, *reserve;

            s32 (*slots)[10] = &s->slots;
            (*slots)[count] = i;
            local = D_001721E0.f10 == D_L00_0021E070->ids[i];
            if (s->menu.f230 == -1 && local) func_L00_0071F750(&s->menu, count + 10, 0);
            name = D_L00_0021E070->names[i];
            func_0011A518(text, 0, sizeof(text));
            length = func_0011AB04(name);
            suffix = D_002216F0;
            reserve = D_002216F8;
            if (length >= 2 && (u8)name[length - 2] == '~' && (u8)name[length - 1] == '2') {
                suffix = D_00221700;
                reserve = D_00221708;
            }
            width = (s32)(func_L00_0069C148(s->menu.f240 | D_L00_004EEAA0[i]) * 512.0f);
            scale = ((Methods *)s->menu.fB0[count + 10]->f58)->scale(s->menu.fB0[count + 10]);
            fit = func_L00_007646F0((s32)name, (s32)(width * 0.95f), (s32)reserve, scale);
            func_0011AFC8(text, name, fit);
            if (fit < length) func_0011A5D0(text, suffix);
            if (selected[0] && func_0011A8A0((char *)selected, text) == 0)
                func_L00_0071F750(&s->menu, count + 10, 0);
            ((Methods *)s->menu.fB0[count + 10]->f58)->label(s->menu.fB0[count + 10], text);
            ((Methods *)s->menu.fB0[count + 10]->f58)->setState(s->menu.fB0[count + 10], 4, 0);
            for (j = 0; j < 10; j++) {
                if (D_L00_0021E070->ids[i] == D_L00_0021E070->ids[j]) break;
            }
            icon = func_L00_00780C80(D_L00_0021E070->score[i]) + 0x7570;
            if (icon <= 0x7570) icon = 0x7571;
            s->menu.fB0[count + 20]->f58->f20(s->menu.fB0[count + 20], 2, 0);
            ((Methods *)s->menu.fB0[count + 20]->f58)->icon(s->menu.fB0[count + 20], icon);
            ((Methods *)s->menu.fB0[count + 20]->f58)->color(s->menu.fB0[count + 20], 0x70B6AB9E);
            if (i == j && (D_L00_0021E070->flags >> D_L00_0021E070->ids[i]) & 1) {
                ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 2, 0);
                if (func_00162868(D_L00_0021E070->ids[i]))
                    ((Methods *)s->menu.fB0[count + 30]->f58)->color(s->menu.fB0[count + 30], 0x706EC8FF);
                else
                    ((Methods *)s->menu.fB0[count + 30]->f58)->color(s->menu.fB0[count + 30], 0x386EC8FF);
            } else {
                ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 1, 0);
            }
            if (D_L00_0021E070->state[i] >= 6) {
                ((Methods *)s->menu.fB0[count + 40]->f58)->icon(s->menu.fB0[count + 40], 0x756E);
                ((Methods *)s->menu.fB0[count + 40]->f58)->color(s->menu.fB0[count + 40], 0x8000A000);
                s->menu.fB0[count + 40]->f58->f20(s->menu.fB0[count + 40], 2, 0);
            } else {
                s->menu.fB0[count + 40]->f58->f20(s->menu.fB0[count + 40], 1, 0);
            }
            if (local) {
                ((Methods *)s->menu.fB0[count + 10]->f58)->color(s->menu.fB0[count + 10],
                    func_00454480(0x80D6CBBE, 0x8008B004, 0.4f));
                if (s->selectLocal) {
                    func_L00_0071F750(&s->menu, count + 10, 0);
                    s->selectLocal = 0;
                }
            } else {
                ((Methods *)s->menu.fB0[count + 10]->f58)->color(s->menu.fB0[count + 10], 0x80D6CBBE);
            }
            func_L00_0069D408(s->menu.f240 | D_L00_004EEAA0[count], func_00499650(D_L00_0021E070->teams[i], 0));
            func_00506000(s->menu.f240 | D_L00_004EEAA0[count], 1);
            count++;
        } else if (D_001721E0.pad22C[0x250 - 0x22C]) {
            D_L00_0021E070->state[i] = 0;
        }
    }
    func_0011D920(text, D_00221710, count, 10);
    ((Methods *)s->menu.fB0[7]->f58)->text(s->menu.fB0[7], D_002216E0);
    if (s->menu.f230 >= count + 10 && s->menu.f230 < 20) {
        func_L00_0071F750(&s->menu, count + 9, 0);
        func_L00_0071B9B0(&s->menu);
    }
    for (; count < 10; count++) {
        func_00506000(s->menu.f240 | D_L00_004EEAA0[count], 0);
        ((Methods *)s->menu.fB0[count + 10]->f58)->label(s->menu.fB0[count + 10], D_002216E0);
        ((Methods *)s->menu.fB0[count + 10]->f58)->setState(s->menu.fB0[count + 10], 1, 0);
        ((Methods *)s->menu.fB0[count + 20]->f58)->setState(s->menu.fB0[count + 20], 1, 0);
        ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 1, 0);
        ((Methods *)s->menu.fB0[count + 40]->f58)->setState(s->menu.fB0[count + 40], 1, 0);
        *(s32 *)((u8 *)s->slots + 4 * count) = -1;
    }
}
