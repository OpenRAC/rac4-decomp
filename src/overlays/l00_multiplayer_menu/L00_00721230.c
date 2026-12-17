#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
extern void *D_002233A4;
extern struct Context *D_00220D14;

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
    u8 pad48[0x44];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x38C - 0x244];
    s32 index;
} Menu;

struct Context {
    u8 pad00[0xD8];
    void *list;
    u8 padDC[0x118 - 0xDC];
    s32 next, mode;
};

typedef struct {
    u8 pad00[0x34];
    s32 *account;
    u8 pad38[4];
    u8 *profile;
    u8 pad40[0x20];
    void *object;
} Session;

extern s32 func_L00_00721568(Menu *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_0071BA48(void *, u32);
extern void func_L00_00721A28(void *);
extern void func_L00_00721760(Menu *);
extern void func_L00_00721688(Menu *);
extern void func_L00_00721758(void *);
extern s32 func_L00_0071B550(PalMultiplayerMenu *, s32);
/* This caller discards the sound result. The s32 prototype changes the session load at +0x1E0. */
extern void func_L00_007647B0(s32);
extern void func_L00_00750918(void *, s32, u8);
extern s32 func_L00_00778C58(void *, s32, s32 *);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_007692B0(u8 *, s32);
extern s32 func_L00_00767A50(u8 *, s32);

static inline void updateHint(Menu *s)
{
    if (s->base.f230 != -1) {
        PalMenuItem *item = s->base.fB0[s->base.f230];
        func_L00_0071BA48(s, ((Methods *)item->f58)->hint(item));
    } else {
        func_L00_0071BA48(s, 0xFFFFFFFF);
    }
}

/* Refresh the profile list and route the selected menu action. */
s32 func_L00_00721230(Menu *s, s32 input)
{
    s32 result;
    s32 a, b, c;
    u8 *profile = ((Session *)D_002233A4)->profile;

    if (func_L00_00721568(s)) return 1;
    a = ((Methods *)s->base.fB0[3]->f58)->get90(s->base.fB0[3]);
    b = ((Methods *)s->base.fB0[3]->f58)->get8C(s->base.fB0[3]);
    c = ((Methods *)s->base.fB0[3]->f58)->get94(s->base.fB0[3]);
    func_L00_00764958(a, b, c, s->base.f240 | 0x1B, s->base.f240 | 0x1C, s->base.f240 | 0x1A,
                      s->base.f240 | 0x19, s->base.f240 | 0x17);
    updateHint(s);
    func_L00_00721A28(s);
    func_L00_00721760(s);
    func_L00_00721688(s);
    func_L00_00721758(s);
    if (func_L00_0071B550(&s->base, input)) goto consumed;
    if (input == 7) {
        switch (s->base.f230) {
        case 3:
            func_L00_007647B0(5);
            if (s->index >= 0) {
                func_L00_00750918(D_00220D14->list, s->index, 1);
                D_00220D14->next = 29;
            }
            return 1;
        case 11:
            func_L00_007647B0(58);
            D_00220D14->next = 6;
            return 1;
        case 10: {
            s32 id = *(s32 *)profile;
            if (id == -1) {
consumed:
                return 1;
            }
            func_L00_007647B0(56);
            if (func_L00_00778C58(((Session *)D_002233A4)->object, id, &result))
                D_00220D14->next = 10;
            return 1;
        }
        case 12: {
            struct Context *ctx = D_00220D14;
            const char *title = func_0045E038(0x1395);
            if (func_L00_00719A28(ctx, (s32)title, (s32)func_0045E038(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                func_L00_007692B0(((Session *)D_002233A4)->profile, *((Session *)D_002233A4)->account);
                func_L00_00767A50(((Session *)D_002233A4)->profile, 0);
                D_00220D14->mode = 7;
            }
            return 1;
        }
        }
    }
    if (input) func_L00_007647B0(5);
    updateHint(s);
    return 0;
}
