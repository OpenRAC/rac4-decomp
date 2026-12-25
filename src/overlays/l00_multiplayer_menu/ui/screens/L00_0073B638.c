#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x48];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj {
    u8 pad0[0xC8];
    Widget *xC8;
    u8 padCC[0xF4 - 0xCC];
    Widget *xF4[5];
    u8 pad108[0x240 - 0x108];
    s32 x240;
    u8 pad244[0x350 - 0x244];
    s32 x350;
    u8 pad354[0x370 - 0x354];
    u8 x370[0x50];
    u8 x3C0;
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

typedef struct Prof {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0xB8 - 0x38];
    u8 xB8;
    u8 padB9[0xFD - 0xB9];
    u8 xFD;
    char xFE[0x258 - 0xFE];
    s32 x258;
} Prof;

typedef struct Room {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} Room;

typedef struct Glob {
    u8 pad0[0x3C];
    s32 x3C;
    s32 x40;
    u8 pad44[0x68 - 0x44];
    s32 x68;
} Glob;

s32 D_00221100 = 0;
s32 D_00221104 = 0;
u8 D_00221108 = 0;
u8 D_00221109 = 0;
extern u8 D_00220A20;
extern u8 D_00220A21;
extern u8 D_00171D38[];
extern Prof online_session_state;
extern Room match_results;
extern Glob *mp_session;
extern char D_004BD100[];

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071B3C8(Obj *);
extern void *libc_memset(void *, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text_level(s32, char *);
extern void func_L00_0073CC80(Obj *);
extern void func_L00_0073CE78(Obj *);
extern void match_results_menu_show_team_scores(Obj *);
extern void func_00162760(s32);
extern void func_L00_007698F0(s32);
extern s32 mp_skill_finish_match(void);
extern char *libc_strcpy(void *, void *);
extern s32 func_L00_0077CBF8(s32);
extern s32 libc_snprintf(char *, s32, char *, ...);
extern void func_L00_0076CD18(s32, char *, Room *, s32, void *, s32);
extern void func_L00_0073AAA0(void);

/* Opens the results screen: titles its three tabs, hides the table, shows the team scores and
   resets the selection state. When the player is in a game it also sends the match record
   through the online connection. */
void func_L00_0073B638(Obj *menu) {
    Pairs tabs;
    Pairs t;
    char buf[0x100];
    char name[0x40];
    u32 i;
    s32 j;

    func_L00_0071BE28(menu, 0x1A, 0xFFFFFFFF);
    func_L00_0071B3C8(menu);
    libc_memset(&t.p[0], 0, 8);
    t.p[0].a = 0x2C;
    t.p[0].b = text_get(0x240D);
    libc_memset(&t.p[1], 0, 8);
    t.p[1].a = 0x2B;
    t.p[1].b = text_get(0x23C6);
    libc_memset(&t.p[2], 0, 8);
    t.p[2].a = 0x2A;
    t.p[2].b = text_get(0x100);
    tabs = t;
    for (i = 0; i < 3; i++) {
        gui_element_set_text_level(menu->x240 | tabs.p[i].a, tabs.p[i].b);
    }
    func_L00_0073CC80(menu);
    func_L00_0073CE78(menu);
    match_results_menu_show_team_scores(menu);
    menu->xC8->vt->setText(menu->xC8, text_get(0x1297));
    if (D_00171D38[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            menu->xF4[j]->vt->setScale(menu->xF4[j], 0.9f, 0.9f);
        }
    }
    if (online_session_state.x258 == 0) {
        func_00162760(1);
    }
    menu->x350 = 0;
    D_00221100 = -1;
    D_00220A20 = 1;
    D_00221104 = -1;
    D_00221108 = 0;
    D_00221109 = 0;
    D_00220A21 = 0;
    if (online_session_state.xB8 != 0 && online_session_state.xFD != 0) {
        func_L00_007698F0(mp_session->x3C);
    }
    menu->x3C0 = 0;
    if (match_results.x0 > 0) {
        match_results.x7B9 = mp_skill_finish_match() == 2;
        if (mp_session != 0) {
            s32 room = mp_session->x40;
            if (room != 0) {
                s32 who = mp_session->x68;
                libc_strcpy(name, online_session_state.xFE);
                libc_snprintf(buf, 0x100, D_004BD100, online_session_state.x34, func_L00_0077CBF8(who));
                func_L00_0076CD18(room, buf, &match_results, 0x888, (void *)func_L00_0073AAA0, 0);
            }
        }
    }
    libc_memset(menu->x370, 0, 0x50);
}
