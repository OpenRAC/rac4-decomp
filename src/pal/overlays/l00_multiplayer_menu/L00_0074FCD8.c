#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/profile_001721E0.h"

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

extern u8 D_00171E75[];
struct Context *D_00220DD4 = NULL;

extern void func_L00_00750A98(Screen *);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_007505B0(Screen *);
extern s32 func_L00_00750400(Screen *, s32);
extern s32 func_L00_0071B550(PalMultiplayerMenu *, s32);
extern void func_L00_007697C0(s32);
extern const char *func_0045E850(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_00719C68(void *, s32, const u32 *, s32, s32, s32, s32);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_L00_0072EF68(u8 *);
extern s32 func_L00_00711368(void);
extern s32 func_L00_0076CA60(u8 *, s32);
extern void func_L00_00750918(void *, s32, u8);
extern void func_L00_0071F8B0(void *, u32);

static inline void refresh(Screen *s, s32 row, s32 first)
{
    s32 a = ((Methods *)s->menu.fB0[row]->f58)->get90(s->menu.fB0[row]);
    s32 b = ((Methods *)s->menu.fB0[row]->f58)->get8C(s->menu.fB0[row]);
    s32 c = ((Methods *)s->menu.fB0[row]->f58)->get94(s->menu.fB0[row]);
    s32 t = s->menu.f240;
    func_L00_00769968(a, b, c, t | (first + 4), t | (first + 5), t | (first + 3), t | (first + 2), t | first);
}

/* Route menu actions and update the focus-specific help and description. */
s32 func_L00_0074FCD8(Screen *s, s32 input)
{
    struct Context *ctx = D_00220DD4;
    s32 msg, index;
    const char *text;

    func_L00_00750A98(s);
    refresh(s, 12, 3);
    if (func_L00_007505B0(s)) return 1;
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
        func_L00_0071FD20(s, msg, 2, 0x15, 0xFFFFFFFF);
    }
    if (s->menu.f230 == 9) {
        s->menu.fB0[14]->f58->f20(s->menu.fB0[14], 1, 0);
        if (input == 7 || input == 3 || input == 4) {
            ((Methods *)s->menu.fB0[9]->f58)->input(s->menu.fB0[9], input);
            D_001721E0.f14 = ctx->mode = ((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]);
            if (((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]) == 1)
                D_001721E0.region20.bytes[0x182 - 0x20] = 0;
            else if (((Methods *)s->menu.fB0[9]->f58)->value(s->menu.fB0[9]) == 2)
                D_001721E0.region20.bytes[0x182 - 0x20] = 1;
            return 1;
        }
    } else {
        s->menu.fB0[14]->f58->f20(s->menu.fB0[14], 2, 0);
    }
    if (func_L00_00750400(s, input)) {
        func_L00_007697C0(0x75);
        return 1;
    }
    if (func_L00_0071B550(&s->menu, input)) return 1;
    if (input == 5) {
        const char *title;

        func_L00_007697C0(7);
        title = func_0045E850(0xF64);
        if (func_L00_00719A28(ctx, (s32)title, (s32)func_0045E850(0x1031), 3, 0, 1, 0, 0.6f) == 1) {
            func_L00_007697C0(0x23);
            ctx->next = 0x2A;
            return 1;
        }
        func_L00_007697C0(8);
        return 1;
    }
    if (input == 7) {
        switch (s->menu.f230) {
        case 2: {
            const char *options[6] = {
                func_0045E850(0xFBF), func_0045E850(0x2EA1), func_0045E850(0x2EC7),
                func_0045E850(0x2EC8), func_0045E850(0x10E2), func_0045E850(0x2EA2)
            };
            func_L00_007697C0(0x7A);
            s->selection = func_L00_00719C68(ctx, (s32)func_0045E850(0x342F), (const u32 *)options, 6, 0, 0, 0);
            func_L00_007697C0(0x7B);
            if (s->selection != -1) {
                s->time = (s32)func_0012FEB0(func_0012E370(), 0x24000);
                s->pending = 1;
            }
            return 1;
        }
        case 3:
            func_L00_007697C0(0x24);
            func_L00_0072EF68(ctx->screen);
            ctx->next = 12;
            return 1;
        case 4:
            func_L00_007697C0(0x7E);
            func_L00_007697C0(0x25);
            ctx->next = 15;
            return 1;
        case 7:
            func_L00_007697C0(0x2A);
            ctx->next = 0x24;
            return 1;
        case 8:
            func_L00_007697C0(0x7F);
            if (func_L00_00711368()) {
                ctx->next = 0x1C;
            } else {
                const char *title = func_0045E850(0x2EDE);
                func_L00_00719A28(ctx, (s32)title, (s32)func_0045E850(0x2EDD), 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 5:
            func_L00_007697C0(0x29);
            ctx->next = 3;
            return 1;
        case 6: {
            u8 *profile = ((Session *)D_002234A4)->profile;

            func_L00_0076CA60(profile, 0);
            if (profile[0x30]) ctx->next = 8;
            else if (*(s32 *)profile == -1) ctx->next = 7;
            else ctx->next = 5;
            func_L00_007697C0(0x28);
            return 1;
        }
        case 12:
            index = palMenuListMethods(s->menu.fB0[12])->getValue(s->menu.fB0[12]);
            if (index != -1) {
                func_L00_00750918(ctx->list, s->ids[index], 1);
                func_L00_007697C0(0x2B);
                ctx->next = 0x1D;
            }
            return 1;
        }
    }
    if (s->menu.f230 != -1) {
        PalMenuItem *item = s->menu.fB0[s->menu.f230];
        func_L00_0071F8B0(s, ((Methods *)item->f58)->hint(item));
    } else {
        func_L00_0071F8B0(s, 0xFFFFFFFF);
    }
    text = NULL;
    ((Methods *)s->menu.fB0[2]->f58)->label(s->menu.fB0[2], func_0045E850(0x10DA));
    ((Methods *)s->menu.fB0[3]->f58)->label(s->menu.fB0[3], func_0045E850(0xF82));
    ((Methods *)s->menu.fB0[4]->f58)->label(s->menu.fB0[4], func_0045E850(0xF65));
    ((Methods *)s->menu.fB0[8]->f58)->label(s->menu.fB0[8], func_0045E850(0x2421));
    switch (s->menu.f230) {
    case 2: text = func_0045E850(0x3269); break;
    case 4: text = func_0045E850(0x10DD); break;
    case 8: text = func_0045E850(0x305D); break;
    case 7: text = func_0045E850(0x10E1); break;
    case 6: text = func_0045E850(0x10E0); break;
    case 3: text = func_0045E850(0x11F0); break;
    case 9: text = func_0045E850(0x3520); break;
    case 5:
    case 12: text = func_0045E850(0x10DF); break;
    }
    if (text) {
        if (s->menu.f230 == 2 && D_00171E75[0] == 2)
            ((Methods *)s->menu.fB0[10]->f58)->scale(s->menu.fB0[10], 0.9f, 0.9f);
        else
            ((Methods *)s->menu.fB0[10]->f58)->scale(s->menu.fB0[10], 1.0f, 1.0f);
        ((Methods *)s->menu.fB0[10]->f58)->description(s->menu.fB0[10], text);
    }
    return 0;
}
