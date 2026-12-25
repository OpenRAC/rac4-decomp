/* cflags: -fno-gcse */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

#define F(p, T, off) (*(T *)((u8 *)(p) + (off)))

typedef struct {
    PalMenuItemMethods base;
    void (*set)(PalMenuItem *, s32, s32);
    u8 pad28[0x1C];
    u32 (*hint)(PalMenuItem *);
    u8 pad48[0x44];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
    u8 pad98[0xC];
    void (*select)(PalMenuItem *, s32);
    s32 (*selected)(PalMenuItem *);
    u8 padAC[0x14];
    s32 (*changed)(PalMenuItem *);
    u8 padC4[0x10];
    void (*setTime)(PalMenuItem *, s32);
    s32 (*time)(PalMenuItem *);
    s32 (*active)(PalMenuItem *);
    u8 padE0[8];
    void (*text)(PalMenuItem *, const char *);
    u8 padEC[0x30];
    s32 (*width)(PalMenuItem *, s32);
    f32 (*scale)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    char name[64];
    u8 enabled;
    u8 pad2A1[0x708 - 0x2A1];
    s32 count;
    s32 ids[10];
    s32 f734[5];
    u8 flags[4];
    u8 f74C;
} Menu;

struct Context {
    u8 pad0[0x100];
    u8 *editor;
    u8 pad104[4];
    u8 *popup;
    u8 pad10C[12];
    s32 screen;
};

extern u8 D_00171E75[], D_L00_00220B10;
extern char D_L00_00221018[], D_L00_00221020[];
extern s32 mp_lobby_slots[], D_L00_00220B54, D_L00_00220B58;
extern void *libc_memset(void *, s32, s32);
extern char *func_0011A5D0(char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern const char *func_0045E850(s32);
extern s32 func_L00_006A1230(s32, f32, f32);
extern void func_L00_0070EEB8(void);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern void func_L00_0071DC60(struct Context *, s32, s32);
extern void func_L00_0071DCD8(struct Context *, s32, s32);
extern void func_L00_0071EA40(u8 *, s32);
extern s32 func_L00_0071EA78(u8 *);
extern u8 *func_L00_0071EAB8(u8 *);
extern s32 func_L00_0071F3B8(PalMultiplayerMenu *, s32);
extern void func_L00_0071F8B0(PalMultiplayerMenu *, u32);
extern void func_L00_00731698(void *);
extern s32 func_L00_00731738(Menu *);
extern void create_game_menu_set_mode_options(Menu *);
extern void create_game_menu_apply_map(Menu *);
extern s32 func_L00_00741FF8(s32);
extern void func_L00_00742048(s32, s32, s32);
extern s32 func_L00_007694B8(s32);
extern s32 func_L00_00769700(s32, s32, s32, f32);
extern s32 func_L00_007697C0(s32);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00769E58(s32);

static inline Methods *methods(PalMenuItem *p)
{
    return (Methods *)p->f58;
}

static inline s32 value(PalMenuItem *p)
{
    return methods(p)->selected(p);
}

static inline void set(PalMenuItem *p, s32 mode)
{
    methods(p)->set(p, mode, 0);
}

static inline void show(PalMenuItem *p, s32 mode)
{
    p->f58->f20(p, mode, 0);
}

static inline u8 *popup(struct Context *ctx)
{
    u8 *p = ctx->popup;
    return p && p[0xA8] == 1 ? p : NULL;
}

static inline void refresh(Menu *s)
{
    s32 a = methods(s->menu.fB0[34])->get90(s->menu.fB0[34]);
    s32 b = methods(s->menu.fB0[34])->get8C(s->menu.fB0[34]);
    s32 c = methods(s->menu.fB0[34])->get94(s->menu.fB0[34]);
    s32 t = s->menu.f240;
    func_L00_00769968(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);
}

static inline void resetScale(Menu *s)
{
    s32 i;
    f32 scale = 1.0f;
    for (i = 0; i < 10; i++) {
        func_L00_006A1230(s->menu.f240 | (0x48 - i), scale, scale);
        func_L00_006A1230(s->menu.f240 | (0x3E - i), scale, scale);
    }
}

typedef struct {
    u8 pad0[0x18];
    char prompt[0x110];
    s32 length;
    u8 pad12C[0x49C - 0x12C];
    u8 first, last;
} EditorItem;

typedef struct { u8 v; } Flag;

static inline u8 current(s32 none)
{
    s32 id = *F(D_002234A4, s32 *, 0x34);
    Flag r;
    r.v = 0;
    if (id != none) r.v = id == mp_lobby_slots[0];
    return r.v;
}

/* Handle list navigation, text input and the option dialogs. */
s32 func_L00_007308B0(Menu *s, s32 action)
{
    s32 handled = 0;
    struct Context *ctx = mp_menu_manager;
    PalMenuItem *p;
    s32 delay;

    refresh(s);
    if (D_00171E75[0] == 5) {
        s32 first;
        resetScale(s);
        first = methods(s->menu.fB0[34])->get90(s->menu.fB0[34]);
        if (first < 7) {
            func_L00_006A1230(s->menu.f240 | (first + 0x42), 0.9f, 0.9f);
            func_L00_006A1230(s->menu.f240 | (first + 0x38), 0.9f, 0.9f);
        }
        if (first < 9) {
            func_L00_006A1230(s->menu.f240 | (first + 0x40), 0.8f, 0.8f);
            func_L00_006A1230(s->menu.f240 | (first + 0x36), 0.8f, 0.8f);
        }
    } else if (D_00171E75[0] == 3) {
        resetScale(s);
        if (!value(s->menu.fB0[3])) {
            s32 first = methods(s->menu.fB0[34])->get90(s->menu.fB0[34]);
            s32 last = first + methods(s->menu.fB0[34])->get8C(s->menu.fB0[34]) - 1;
            if (first <= 14 && last >= 14) {
                func_L00_006A1230(s->menu.f240 | (first + 0x3A), 0.9f, 0.9f);
                func_L00_006A1230(s->menu.f240 | (first + 0x30), 0.9f, 0.9f);
            }
            if (first <= 15 && last >= 15) {
                func_L00_006A1230(s->menu.f240 | (first + 0x39), 0.9f, 0.9f);
                func_L00_006A1230(s->menu.f240 | (first + 0x2F), 0.9f, 0.9f);
            }
        }
    }
    if (!value(s->menu.fB0[8])) show(s->menu.fB0[36], 3);
    else show(s->menu.fB0[36], 4);
    if (s->menu.fB0[8]->f4 != 3)
        s->f74C = value(s->menu.fB0[8]) != 0;
    if (value(s->menu.fB0[4]) == func_L00_007694B8(0x29) || value(s->menu.fB0[4]) == func_L00_007694B8(0x30)) {
        if (s->menu.f230 == 8 && (action == 7 || action == 3 || action == 4)) handled = 1;
    } else if (value(s->menu.fB0[34]) == 5 && (action == 7 || action == 3 || action == 4) && !s->f74C) {
        s32 i;
        for (i = 0; i < 4; i++) s->flags[i] = 1;
    }
    if (s->menu.f230 == 34 && action == 7 && !value(s->menu.fB0[34])) {
        if (!popup(mp_menu_manager)) {
            s32 accept = 1;
            u8 *editor = mp_menu_manager->editor;
            struct Context *context;
            EditorItem *p;
            s32 saved, length, first, last, result;

            saved = func_L00_0071EA78(editor);
            context = mp_menu_manager;
            p = (EditorItem *)s->menu.fB0[2];
            length = p->length;
            first = p->first;
            last = p->last;
            result = func_L00_0071D9E8(context, p->prompt, s->name, 0, length, first, last, NULL, accept);
            func_L00_0071EA40(editor, saved);
            if (result == accept) {
                char buf[80];
                s32 len, width, fit;
                f32 scale;

                libc_strcpy(s->name, (char *)func_L00_0071EAB8(editor));
                libc_memset(buf, 0, 80);
                len = libc_strlen(s->name);
                width = methods(s->menu.fB0[2])->width(s->menu.fB0[2], s->menu.f240);
                scale = methods(s->menu.fB0[2])->scale(s->menu.fB0[2]);
                fit = func_L00_00769700((s32)s->name, (s32)(width * 0.6f), (s32)D_L00_00221018, scale);
                libc_strncpy(buf, s->name, fit);
                if (fit < len) func_0011A5D0(buf, D_L00_00221020);
                methods(s->menu.fB0[2])->text(s->menu.fB0[2], buf);
            }
        }
        handled = 1;
    }
    if (!value(s->menu.fB0[3])) {
        if (value(s->menu.fB0[18]) == 1) {
            set(s->menu.fB0[14], 3);
            set(s->menu.fB0[13], 0);
            set(s->menu.fB0[15], 0);
        } else if (value(s->menu.fB0[18]) == 2) {
            set(s->menu.fB0[14], 3);
            set(s->menu.fB0[13], 3);
            set(s->menu.fB0[15], 3);
        } else {
            set(s->menu.fB0[14], 0);
            set(s->menu.fB0[13], 0);
            set(s->menu.fB0[15], 0);
        }
    }
    if (!handled) handled = func_L00_0071F3B8(&s->menu, action);

    p = NULL;
    delay = 0;
    if (value(s->menu.fB0[3]) == 0) {
        p = s->menu.fB0[14];
        delay = 70;
    } else if (value(s->menu.fB0[3]) == 1) {
        p = s->menu.fB0[26];
        delay = 60;
    } else if (value(s->menu.fB0[3]) == 2) {
        p = s->menu.fB0[31];
        delay = 10;
    } else if (value(s->menu.fB0[3]) == 3) {
        p = s->menu.fB0[22];
        delay = 3;
    } else if (value(s->menu.fB0[3]) == 4) {
        p = s->menu.fB0[19];
        delay = 10;
    }
    if (p) {
        if (methods(s->menu.fB0[6])->active(s->menu.fB0[6])) {
            if (!methods(s->menu.fB0[6])->time(s->menu.fB0[6]) && !methods(p)->time(p))
                methods(p)->setTime(p, delay);
        } else if (methods(p)->active(p)) {
            if (!methods(p)->time(p) && !methods(s->menu.fB0[6])->time(s->menu.fB0[6]))
                methods(s->menu.fB0[6])->setTime(s->menu.fB0[6], 20);
        } else if (!methods(s->menu.fB0[6])->time(s->menu.fB0[6]) && !methods(p)->time(p)) {
            methods(s->menu.fB0[6])->setTime(s->menu.fB0[6], 20);
        }
    }
    if (value(s->menu.fB0[3]) == 4) {
        if (methods(s->menu.fB0[20])->changed(s->menu.fB0[20])) {
            if (value(s->menu.fB0[20]) == 1) methods(s->menu.fB0[19])->setTime(s->menu.fB0[19], 0);
        } else if (methods(s->menu.fB0[19])->time(s->menu.fB0[19])) {
            methods(s->menu.fB0[20])->select(s->menu.fB0[20], 0);
        }
    }
    if (methods(s->menu.fB0[3])->changed(s->menu.fB0[3])) create_game_menu_set_mode_options(s);
    if (methods(s->menu.fB0[4])->changed(s->menu.fB0[4])) create_game_menu_apply_map(s);
    func_L00_00731698(s);
    if (action == 5) {
        s32 none = -1;
        s32 leave = 1;
        if (~mp_lobby_slots[0] && current(none)) {
            if (mp_lobby_move_to_new_channel()) {
                mp_menu_manager->screen = 28;
                leave = 0;
            } else {
                func_L00_0071D890(ctx, (s32)func_0045E850(0x3105), (s32)func_0045E850(0x3639), 4, func_L00_0071DD50, 0, 0.6f, 0);
                mp_lobby_disband();
            }
        }
        if (D_L00_00220B10) {
            if (func_L00_0071D890(ctx, (s32)func_0045E850(0x3422), (s32)func_0045E850(0x3423), 3, NULL, 0, 0.6f, 0) == 2)
                leave = 0;
            else func_L00_0070EEB8();
        }
        if (leave) {
            mp_menu_manager->screen = 42;
            if (F(s, s32, 0xA0) == 27) func_L00_007697C0(46);
            if (s->enabled) {
                s32 i;
                for (i = 0; i < s->count; i++) func_L00_00741FF8(s->ids[i]);
            }
        }
        handled = 1;
    } else if (action == 7 && s->menu.f230 == 35) {
        func_L00_007697C0(83);
        func_L00_0071DCD8(mp_menu_manager, (s32)s->f734, 0);
    } else if (action == 7 && s->menu.f230 == 36) {
        s32 choice[4];
        s32 *available = (s32 *)func_L00_00769E58(value(s->menu.fB0[4]));
        s32 *out = choice;
        s32 i, j;
        for (i = 0; i < 4; i++) {
            if (available[i] == 0) {
                out[i] = -1;
            } else {
                out[i] = s->flags[i] == 1;
            }
        }
        func_L00_007697C0(84);
        func_L00_0071DC60(mp_menu_manager, (s32)choice, 0);
        for (j = 0; j < 4; j++) {
            if (out[j] != -1) {
                s->flags[j] = out[j] == 1;
            }
        }
    } else if (action == 6 || (action == 7 && s->menu.f230 == 37)) {
        func_L00_007697C0(47);
        if (func_L00_00731738(s)) {
            s32 a = D_L00_00220B54, b = D_L00_00220B58;
            if (s->enabled) {
                s32 i;
                for (i = 0; i < s->count; i++) func_L00_00742048(s->ids[i], a, b);
            }
            handled = 1;
        }
    }
    if (s->menu.f230 != -1) {
        PalMenuItem *selected = s->menu.fB0[s->menu.f230];
        func_L00_0071F8B0(&s->menu, methods(selected)->hint(selected));
    } else {
        func_L00_0071F8B0(&s->menu, 0xFFFFFFFF);
    }
    return handled;
}
