#include "common.h"
/* The pointed-to layout remains unclassified. */
extern void *D_002233A4;

typedef struct Type1 MultiplayerMenu;

extern struct Context *D_00220D14;

void func_L00_0071F2E0(MultiplayerMenu *menu);
void func_L00_0071FCE8(s32 menu);
void func_L00_0071BEB8(void *menu, s32 message, s32 mode, s32 flags, u32 extra);
s32 func_L00_00773AF8(u8 *state, s32 id, char *name, s32 mode, s32 arg4, s32 arg5, s32 arg6);

typedef struct MenuItem MenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(MenuItem *);
    u8 pad14[8];
    void (*f1C)(MenuItem *);
    void (*f20)(MenuItem *, s32, s32);
} MenuItemMethods;

struct MenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    MenuItemMethods *f58;
};

typedef struct {
    MenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(MenuItem *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(MenuItem *);
    u8 pad98[0xC];
    void (*setValue)(MenuItem *, s32);
    s32 (*getValue)(MenuItem *);
} MenuListMethods;

static inline MenuListMethods *palMenuListMethods(MenuItem *item)
{
    return (MenuListMethods *)item->f58;
}

struct Type1 {
    u8 pad00[0xC];
    MenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    MenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 f240;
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
extern Type4 D_00172160;

typedef struct {
    u8 pad00[0x18];
    void (*input)(MenuItem *, s32);
    u8 pad1C[0xC];
    void (*label)(MenuItem *, const char *);
    u8 pad2C[0x18];
    u32 (*hint)(MenuItem *);
    void (*scale)(MenuItem *, f32, f32);
    u8 pad4C[0x40];
    s32 (*get8C)(MenuItem *);
    s32 (*get90)(MenuItem *);
    s32 (*get94)(MenuItem *);
    u8 pad98[0x40];
    s32 (*value)(MenuItem *);
    u8 padDC[0xC];
    void (*description)(MenuItem *, const char *);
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

extern u8 D_00171DF5[];
struct Context *D_00220D14 = NULL;

extern void func_L00_0074BE68(Screen *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0074B980(Screen *);
extern s32 func_L00_0074B7D0(Screen *, s32);
extern s32 func_L00_0071B550(MultiplayerMenu *, s32);
extern void func_L00_007647B0(s32);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_00719C68(void *, s32, const u32 *, s32, s32, s32, s32);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_L00_0072EF68(u8 *);
extern s32 func_L00_0070D548(void);
extern s32 func_L00_00767A50(u8 *, s32);
extern void func_L00_00750918(void *, s32, u8);
extern void func_L00_0071BA48(void *, u32);

static inline void refresh(Screen *s, s32 row, s32 first)
{
    s32 a = ((Methods *)s->menu.fB0[row]->f58)->get90(s->menu.fB0[row]);
    s32 b = ((Methods *)s->menu.fB0[row]->f58)->get8C(s->menu.fB0[row]);
    s32 c = ((Methods *)s->menu.fB0[row]->f58)->get94(s->menu.fB0[row]);
    s32 t = s->menu.f240;
    func_L00_00764958(a, b, c, t | (first + 4), t | (first + 5), t | (first + 3), t | (first + 2), t | first);
}

/* Route menu actions and update the focus-specific help and description. */
s32 func_L00_0074B0A8(Screen *s, s32 input)
{
    struct Context *ctx = D_00220D14;
    s32 msg, index;
    const char *text;

    func_L00_0074BE68(s);
    refresh(s, 12, 3);
    if (func_L00_0074B980(s)) return 1;
    if (s->menu.f230 >= 0) {
        if (s->menu.f230 != 12) s->previous_selection = s->menu.f230;
        msg = 0x37;
        switch (s->previous_selection) {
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
        func_L00_0071BEB8(s, msg, 2, 0x15, 0xFFFFFFFF);
    }
    if (s->menu.f230 == 9) {
        s->menu.fB0[14]->f58->f20(s->menu.fB0[14], 1, 0);
        if (input == 7 || input == 3 || input == 4) {
            ((Methods *)s->menu.fB0[9]->f58)->input(s->menu.fB0[9], input);
            D_00172160.f14 = ctx->mode = ((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]);
            if (((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]) == 1)
                D_00172160.region20.bytes[0x182 - 0x20] = 0;
            else if (((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]) == 2)
                D_00172160.region20.bytes[0x182 - 0x20] = 1;
            return 1;
        }
    } else {
        s->menu.fB0[14]->f58->f20(s->menu.fB0[14], 2, 0);
    }
    if (func_L00_0074B7D0(s, input)) {
        func_L00_007647B0(0x75);
        return 1;
    }
    if (func_L00_0071B550(&s->menu, input)) return 1;
    if (input == 5) {
        const char *title;

        func_L00_007647B0(7);
        title = func_0045E038(0xF64);
        if (func_L00_00719A28(ctx, (s32)title, (s32)func_0045E038(0x1031), 3, 0, 1, 0, 0.6f) == 1) {
            func_L00_007647B0(0x23);
            ctx->next = 0x2A;
            return 1;
        }
        func_L00_007647B0(8);
        return 1;
    }
    if (input == 7) {
        switch (s->menu.f230) {
        case 2: {
            const char *options[6] = {
                func_0045E038(0xFBF), func_0045E038(0x2EA1), func_0045E038(0x2EC7),
                func_0045E038(0x2EC8), func_0045E038(0x10E2), func_0045E038(0x2EA2)
            };
            func_L00_007647B0(0x7A);
            s->selection = func_L00_00719C68(ctx, (s32)func_0045E038(0x342F), (const u32 *)options, 6, 0, 0, 0);
            func_L00_007647B0(0x7B);
            if (s->selection != -1) {
                s->time = (s32)func_0012FEB0(func_0012E370(), 0x24000);
                s->pending = 1;
            }
            return 1;
        }
        case 3:
            func_L00_007647B0(0x24);
            func_L00_0072EF68(ctx->screen);
            ctx->next = 12;
            return 1;
        case 4:
            func_L00_007647B0(0x7E);
            func_L00_007647B0(0x25);
            ctx->next = 15;
            return 1;
        case 7:
            func_L00_007647B0(0x2A);
            ctx->next = 0x24;
            return 1;
        case 8:
            func_L00_007647B0(0x7F);
            if (func_L00_0070D548()) {
                ctx->next = 0x1C;
            } else {
                const char *title = func_0045E038(0x2EDE);
                func_L00_00719A28(ctx, (s32)title, (s32)func_0045E038(0x2EDD), 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 5:
            func_L00_007647B0(0x29);
            ctx->next = 3;
            return 1;
        case 6: {
            u8 *profile = ((Session *)D_002233A4)->profile;

            func_L00_00767A50(profile, 0);
            if (profile[0x30]) ctx->next = 8;
            else if (*(s32 *)profile == -1) ctx->next = 7;
            else ctx->next = 5;
            func_L00_007647B0(0x28);
            return 1;
        }
        case 12:
            index = palMenuListMethods(s->menu.fB0[12])->getValue(s->menu.fB0[12]);
            if (index != -1) {
                func_L00_00750918(ctx->list, s->ids[index], 1);
                func_L00_007647B0(0x2B);
                ctx->next = 0x1D;
            }
            return 1;
        }
    }
    if (s->menu.f230 != -1) {
        MenuItem *item = s->menu.fB0[s->menu.f230];
        func_L00_0071BA48(s, ((Methods *)item->f58)->hint(item));
    } else {
        func_L00_0071BA48(s, 0xFFFFFFFF);
    }
    text = NULL;
    ((Methods *)s->menu.fB0[2]->f58)->label(s->menu.fB0[2], func_0045E038(0x10DA));
    ((Methods *)s->menu.fB0[3]->f58)->label(s->menu.fB0[3], func_0045E038(0xF82));
    ((Methods *)s->menu.fB0[4]->f58)->label(s->menu.fB0[4], func_0045E038(0xF65));
    ((Methods *)s->menu.fB0[8]->f58)->label(s->menu.fB0[8], func_0045E038(0x2421));
    switch (s->menu.f230) {
    case 2: text = func_0045E038(0x3269); break;
    case 4: text = func_0045E038(0x10DD); break;
    case 8: text = func_0045E038(0x305D); break;
    case 7: text = func_0045E038(0x10E1); break;
    case 6: text = func_0045E038(0x10E0); break;
    case 3: text = func_0045E038(0x11F0); break;
    case 9: text = func_0045E038(0x3520); break;
    case 5:
    case 12: text = func_0045E038(0x10DF); break;
    }
    if (text) {
        if (s->menu.f230 == 2 && D_00171DF5[0] == 2)
            ((Methods *)s->menu.fB0[10]->f58)->scale(s->menu.fB0[10], 0.9f, 0.9f);
        else
            ((Methods *)s->menu.fB0[10]->f58)->scale(s->menu.fB0[10], 1.0f, 1.0f);
        ((Methods *)s->menu.fB0[10]->f58)->description(s->menu.fB0[10], text);
    }
    return 0;
}
