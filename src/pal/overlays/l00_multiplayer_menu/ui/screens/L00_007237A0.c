#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuListMethods base;
    u8 padAC[8];
    char *(*name)(PalMenuItem *);
    u8 padB8[0x30];
    void (*setText)(PalMenuItem *, char *);
    u8 padEC[8];
    char *(*getText)(PalMenuItem *);
} Methods;

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
} HintMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x20];
    u8 refresh;
    u8 pad265[3];
    s32 count;
    s32 ids[81];
    u8 refreshInvites;
    u8 pad3B1[7];
    s32 invites[83];
    s32 players[80];
    u8 pad644[0x11C4 - 0x644];
    u8 active[80];
    s32 keys[16];
    char names[80][15];
} Menu;

struct Context {
    u8 pad00[0x94];
    u8 *view;
    u8 pad98[0x80];
    s32 next;
};

typedef struct {
    u8 pad00[0x3C];
    u8 *profile;
    u8 pad40[0x1C];
    u8 *service;
} Session;

typedef struct {
    u8 pad00[0x18];
    s32 state;
    s32 id;
} Entry;

extern char D_L00_00220ED8[], D_L00_00220EE0[], D_L00_00220EF0[], D_L00_004BA8D0[];
extern s32 func_L00_0071FCF8(void);
extern void func_L00_00723D00(Menu *);
extern void func_L00_00720060(Menu *);
extern void func_L00_00724308(Menu *);
extern s32 libc_strcmp(const char *, const char *);
extern s32 func_L00_0071B550(PalMultiplayerMenu *, s32);
extern u8 *func_L00_00770FB0(u8 *, char *);
extern s32 func_L00_0076D970(u8 *, s32, char *);
extern u8 *func_L00_0077BD18(u8 *, s32);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void func_L00_0072EF68(u8 *);
extern s32 func_L00_0076DD30(u8 *, s32);
extern s32 func_L00_0076DB48(u8 *, s32, s32, char *);
extern void func_L00_0071F8B0(void *, u32);

static inline Methods *methods(PalMenuItem *p)
{
    return (Methods *)p->f58;
}

static inline void enable(PalMenuItem *p)
{
    if (p->f4 < 4)
        p->f58->f20(p, 4, 0);
}

static inline void disable(PalMenuItem *p)
{
    if (p->f4 >= 4)
        p->f58->f20(p, 3, 0);
}

/* Update the challenge menu and handle invitations, replies and player selection. */
s32 func_L00_007237A0(Menu *screen, s32 input)
{
    u8 *profile;
    char *name;
    Entry *entry;
    char title[256];
    struct Context *ctx;
    PalMenuItem *item;

    if (func_L00_0071FCF8()) return 1;
    func_L00_00723D00(screen);
    func_L00_00720060(screen);
    func_L00_00724308(screen);
    profile = ((Session *)D_002234A4)->profile;
    if (profile[0x30] && screen->count < 16) {
        enable(screen->menu.fB0[6]);
        if (libc_strcmp(methods(screen->menu.fB0[6])->getText(screen->menu.fB0[6]), D_L00_00220ED8))
            enable(screen->menu.fB0[7]);
        else
            disable(screen->menu.fB0[7]);
    } else {
        methods(screen->menu.fB0[6])->setText(screen->menu.fB0[6], D_L00_00220ED8);
        disable(screen->menu.fB0[6]);
        disable(screen->menu.fB0[7]);
    }
    if (func_L00_0071B550(&screen->menu, input) == 1) return 1;
    if (input == 7) {
        if (screen->menu.f230 == 7) {
            name = methods(screen->menu.fB0[6])->getText(screen->menu.fB0[6]);
            if (libc_strcmp(name, D_L00_00220ED8)) {
                entry = (Entry *)func_L00_00770FB0(profile, name);
                if (entry && !entry->state && func_L00_0076D970(profile, entry->id, D_L00_004BA8D0))
                    screen->refresh = 1;
            }
            return 1;
        }
        if (screen->menu.f230 == 3) {
            s32 i = palMenuListMethods(screen->menu.fB0[3])->getValue(screen->menu.fB0[3]);
            s32 id = -1;
            if (i >= 0) id = screen->invites[i];
            if (id >= 0)
                func_L00_0076DB48(profile, id, 1, D_L00_00220EE0);
            screen->refreshInvites = 1;
            return 1;
        }
        if (screen->menu.f230 == 5) {
            s32 i = palMenuListMethods(screen->menu.fB0[5])->getValue(screen->menu.fB0[5]);
            s32 id = -1;
            if (i >= 0) id = screen->players[i];
            if (screen->active[i] == 1) {
                if (id >= 0) {
                    s32 key = screen->keys[i];
                    if (!func_L00_0077BD18(((Session *)D_002234A4)->service, key)) {
                        libc_sprintf(title, func_0045E850(0x3414), screen->names[i]);
                        ctx = mp_menu_manager;
                        mp_menu_show_message_box(ctx, (s32)title, (s32)func_0045E850(0x3415), 4, 0, 0, 0, 0.6f);
                    } else {
                        func_L00_0072EF68(mp_menu_manager->view);
                        mp_menu_manager->next = 12;
                    }
                }
            } else {
                libc_sprintf(title, func_0045E850(0x3416), screen->names[i]);
                ctx = mp_menu_manager;
                mp_menu_show_message_box(ctx, (s32)title, (s32)func_0045E850(0x3417), 4, 0, 0, 0, 0.6f);
            }
            return 1;
        }
    } else if (input == 8) {
        if (screen->menu.f230 == 1) {
            s32 i = palMenuListMethods(screen->menu.fB0[1])->getValue(screen->menu.fB0[1]);
            s32 id = -1;
            if (i >= 0) id = screen->ids[i];
            if (id >= 0) {
                func_L00_0076DD30(profile, id);
                methods(screen->menu.fB0[6])->setText(screen->menu.fB0[6], methods(screen->menu.fB0[1])->name(screen->menu.fB0[1]));
            }
            screen->refresh = 1;
            return 1;
        }
        if (screen->menu.f230 == 3) {
            s32 i = palMenuListMethods(screen->menu.fB0[3])->getValue(screen->menu.fB0[3]);
            s32 id = -1;
            if (i >= 0) id = screen->invites[i];
            if (id >= 0)
                func_L00_0076DB48(profile, id, 3, D_L00_00220EF0);
            screen->refreshInvites = 1;
            return 1;
        }
    }
    if (screen->menu.f230 != -1) {
        item = screen->menu.fB0[screen->menu.f230];
        func_L00_0071F8B0(screen, ((HintMethods *)item->f58)->hint(item));
    } else {
        func_L00_0071F8B0(screen, 0xFFFFFFFF);
    }
    return 0;
}
