/* cflags: -O2 -G8 */
#include "common.h"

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

s32 func_L00_0071B8E8(MultiplayerMenu *menu, s32 index, s32 reason);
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
extern Type4 D_00172160;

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

extern Roster *D_L00_0021DFE8;
extern s32 D_L00_004EE590[];
extern char D_00221620[], D_00221630[], D_00221638[], D_00221640[], D_00221648[], D_00221650[];
extern const char *func_L00_005C9F50(s32);
extern char *func_0011A9EC(char *, const char *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011AB04(const char *);
extern char *func_0011A5D0(char *, const char *);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern f32 func_L00_0069C148(s32);
extern s32 func_L00_007646F0(s32, s32, s32, f32);
extern s32 func_L00_0077B8A0(f32);
extern s32 func_00162868(u32);
extern u32 func_L00_005BD140(u32, u32, f32);
extern u32 func_L00_006201F8(s32, s32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0071B9B0(MultiplayerMenu *);

/* Rebuild the ten roster rows, retaining the selected name where possible. */
void func_L00_0075A8F8(Obj *s)
{
    u8 selected[80];
    char text[80];
    s32 count, i;

    if (!D_L00_0021DFE8) return;
    ((Methods *)s->menu.fB0[6]->f58)->text(s->menu.fB0[6], func_L00_005C9F50(0x1005));
    if (D_00172160.pad22C[0x250 - 0x22C] && !D_L00_0021DFE8->state[0])
        D_L00_0021DFE8->state[0] = 6;
    selected[0] = 0;
    if (s->menu.f230 >= 10 && s->menu.f230 < 20)
        func_0011A9EC((char *)selected, (char *)s->menu.fB0[s->menu.f230] + 0x18);
    count = 0;
    for (i = 0; i < 10; i++) {
        if (D_L00_0021DFE8->ids[i] != 0xFF) {
            s32 local, width, length, fit, j, icon;
            char *name;
            f32 scale;
            const char *suffix, *reserve;

            s32 (*slots)[10] = &s->slots;
            (*slots)[count] = i;
            local = D_00172160.f10 == D_L00_0021DFE8->ids[i];
            if (s->menu.f230 == -1 && local) func_L00_0071B8E8(&s->menu, count + 10, 0);
            name = D_L00_0021DFE8->names[i];
            func_0011A518(text, 0, sizeof(text));
            length = func_0011AB04(name);
            suffix = D_00221630;
            reserve = D_00221638;
            if (length >= 2 && (u8)name[length - 2] == '~' && (u8)name[length - 1] == '2') {
                suffix = D_00221640;
                reserve = D_00221648;
            }
            width = (s32)(func_L00_0069C148(s->menu.f240 | D_L00_004EE590[i]) * 512.0f);
            scale = ((Methods *)s->menu.fB0[count + 10]->f58)->scale(s->menu.fB0[count + 10]);
            fit = func_L00_007646F0((s32)name, (s32)(width * 0.95f), (s32)reserve, scale);
            func_0011AFC8(text, name, fit);
            if (fit < length) func_0011A5D0(text, suffix);
            if (selected[0] && func_0011A8A0((char *)selected, text) == 0)
                func_L00_0071B8E8(&s->menu, count + 10, 0);
            ((Methods *)s->menu.fB0[count + 10]->f58)->label(s->menu.fB0[count + 10], text);
            ((Methods *)s->menu.fB0[count + 10]->f58)->setState(s->menu.fB0[count + 10], 4, 0);
            for (j = 0; j < 10; j++) {
                if (D_L00_0021DFE8->ids[i] == D_L00_0021DFE8->ids[j]) break;
            }
            icon = func_L00_0077B8A0(D_L00_0021DFE8->score[i]) + 0x7570;
            if (icon <= 0x7570) icon = 0x7571;
            s->menu.fB0[count + 20]->f58->f20(s->menu.fB0[count + 20], 2, 0);
            ((Methods *)s->menu.fB0[count + 20]->f58)->icon(s->menu.fB0[count + 20], icon);
            ((Methods *)s->menu.fB0[count + 20]->f58)->color(s->menu.fB0[count + 20], 0x70B6AB9E);
            if (i == j && (D_L00_0021DFE8->flags >> D_L00_0021DFE8->ids[i]) & 1) {
                ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 2, 0);
                if (func_00162868(D_L00_0021DFE8->ids[i]))
                    ((Methods *)s->menu.fB0[count + 30]->f58)->color(s->menu.fB0[count + 30], 0x706EC8FF);
                else
                    ((Methods *)s->menu.fB0[count + 30]->f58)->color(s->menu.fB0[count + 30], 0x386EC8FF);
            } else {
                ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 1, 0);
            }
            if (D_L00_0021DFE8->state[i] >= 6) {
                ((Methods *)s->menu.fB0[count + 40]->f58)->icon(s->menu.fB0[count + 40], 0x756E);
                ((Methods *)s->menu.fB0[count + 40]->f58)->color(s->menu.fB0[count + 40], 0x8000A000);
                s->menu.fB0[count + 40]->f58->f20(s->menu.fB0[count + 40], 2, 0);
            } else {
                s->menu.fB0[count + 40]->f58->f20(s->menu.fB0[count + 40], 1, 0);
            }
            if (local) {
                ((Methods *)s->menu.fB0[count + 10]->f58)->color(s->menu.fB0[count + 10],
                    func_L00_005BD140(0x80D6CBBE, 0x8008B004, 0.4f));
                if (s->selectLocal) {
                    func_L00_0071B8E8(&s->menu, count + 10, 0);
                    s->selectLocal = 0;
                }
            } else {
                ((Methods *)s->menu.fB0[count + 10]->f58)->color(s->menu.fB0[count + 10], 0x80D6CBBE);
            }
            func_L00_0069D408(s->menu.f240 | D_L00_004EE590[count], func_L00_006201F8(D_L00_0021DFE8->teams[i], 0));
            func_L00_0069D028(s->menu.f240 | D_L00_004EE590[count], 1);
            count++;
        } else if (D_00172160.pad22C[0x250 - 0x22C]) {
            D_L00_0021DFE8->state[i] = 0;
        }
    }
    func_0011D920(text, D_00221650, count, 10);
    ((Methods *)s->menu.fB0[7]->f58)->text(s->menu.fB0[7], D_00221620);
    if (s->menu.f230 >= count + 10 && s->menu.f230 < 20) {
        func_L00_0071B8E8(&s->menu, count + 9, 0);
        func_L00_0071B9B0(&s->menu);
    }
    for (; count < 10; count++) {
        func_L00_0069D028(s->menu.f240 | D_L00_004EE590[count], 0);
        ((Methods *)s->menu.fB0[count + 10]->f58)->label(s->menu.fB0[count + 10], D_00221620);
        ((Methods *)s->menu.fB0[count + 10]->f58)->setState(s->menu.fB0[count + 10], 1, 0);
        ((Methods *)s->menu.fB0[count + 20]->f58)->setState(s->menu.fB0[count + 20], 1, 0);
        ((Methods *)s->menu.fB0[count + 30]->f58)->setState(s->menu.fB0[count + 30], 1, 0);
        ((Methods *)s->menu.fB0[count + 40]->f58)->setState(s->menu.fB0[count + 40], 1, 0);
        *(s32 *)((u8 *)s->slots + 4 * count) = -1;
    }
}

