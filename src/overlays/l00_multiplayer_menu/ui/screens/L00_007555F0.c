#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct MenuObj MenuObj;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(MenuObj *, s32, s32);
    u8 pad24[0xE8 - 0x24];
    void (*fE8)(MenuObj *, s32);
} MenuVt;
struct MenuObj {
    u8 pad0[0x58];
    MenuVt *vt;
};

typedef struct {
    u8 pad0[0xD0];
    MenuObj *xD0;
    MenuObj *xD4;
    MenuObj *xD8;
    MenuObj *xDC;
} Menu;

typedef struct {
    u8 pad0[0xA4];
    char xA4[0x80];
    s32 x124;
    u8 pad128[0x2BC - 0x128];
    u8 x2BC[0x3C0 - 0x2BC];
} Entry;

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9[0x18 - 9];
} Slot;

extern s32 mp_session;
extern void *mp_menu_manager;
extern char D_004BF4F0[];
extern Slot mp_listed_players_short[];
extern char *libc_strcpy(char *, char *);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_007086B0(s32 arg0, s32 arg1);
extern s32 func_L00_007087E8(s32 arg0, s32 arg1);
extern void func_L00_00708980(void);
extern s32 func_L00_007089A8(s32, s32);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void mp_web_manager_ensure(u8 *arg0);
extern void mp_web_manager_destroy();
extern s32 func_L00_00755B60(s32 unused0, u8 *arg1, s32 arg2, s32 arg3);
extern s32 func_L00_00755C30(void *arg0, s32 arg1);
extern s32 func_L00_00755E18();
extern s32 func_L00_007647B0(s32);
extern s32 func_L00_0077A178(void *arg0);
extern s32 func_L00_0077A350(u8 *arg0, s32 arg1, s32 arg2);

/* Loads the chosen profile: fetches the profile list, asks for confirmation when the entry has a
   saved login, and shows an error dialog on failure. On success it starts the online connection
   and moves to the next menu. */
void func_L00_007555F0(Menu *page, s32 slot, s32 online) {
    char name[0x80];
    Entry entries[2];
    char buf[0x100];
    u8 *card = *(u8 **)((u8 *)mp_session + 0x64);
    s32 profile_id = 0;
    s32 entry_index = 0;
    s32 result;
    s32 i;
    s32 t;
    void *ctx;

    page->xD4->vt->f20(page->xD4, 1, 0);
    page->xDC->vt->f20(page->xDC, 1, 0);
    page->xD8->vt->f20(page->xD8, 1, 0);
    page->xD0->vt->fE8(page->xD0, func_L00_005C9F50(0xF6A));
    result = func_L00_007086B0((s32)D_004BF4F0, 0x2757);
    if (result != 0) {
        if (func_L00_0077A350(card, (s32)entries, 2) > 0) {
            profile_id = 1;
            if (func_L00_00755B60((s32)page, entries[entry_index].x2BC, (s32)buf, 0x100) != 0) {
                ctx = mp_menu_manager;
                t = func_L00_005C9F50(0x3290);
                if (mp_menu_show_message_box(ctx, t, func_L00_005C9F50(0x3433), 3, 0, 0, 0, 0.6f) == profile_id) {
                    mp_web_manager_ensure(mp_menu_manager);
                    if (func_L00_00755C30(page, (s32)buf) != 0) {
                        result = func_L00_00755E18(page);
                    } else {
                        result = 0;
                    }
                    ((u8 *)mp_menu_manager)[0x5E] = 1;
                    mp_web_manager_destroy(mp_menu_manager);
                } else {
                    result = 0;
                }
            }
            libc_strcpy(name, entries[entry_index].xA4);
            profile_id = entries[entry_index].x124;
        } else {
            result = 0;
        }
        if (result == 0) {
            func_L00_0077A178(*(void **)((u8 *)mp_session + 0x64));
            ctx = mp_menu_manager;
            t = func_L00_005C9F50(0x12CF);
            mp_menu_show_message_box(ctx, t, func_L00_005C9F50(0xF78), 4, 0, 0, 0, 0.6f);
        } else if (func_L00_007087E8((s32)name, profile_id) != 0) {
            page->xD0->vt->fE8(page->xD0, func_L00_005C9F50(0xF76));
            if (func_L00_007089A8(slot, online) == 0) {
                page->xD0->vt->fE8(page->xD0, func_L00_005C9F50(0xF79));
                func_L00_00708980();
            } else {
                if (*(u8 *)(*(u8 **)((u8 *)mp_session + 0x34) + 0x28) == 0) {
                    func_L00_007647B0(0x1E);
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x15;
                } else {
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 2;
                }
                *(u8 *)(*(u8 **)((u8 *)mp_session + 0x38) + 8) = 0;
                for (i = 0; i < 11; i++) {
                    mp_listed_players_short[i].x0 = -1;
                    mp_listed_players_short[i].x4 = 0;
                    mp_listed_players_short[i].x8 = 0;
                }
            }
        }
    }
    page->xD4->vt->f20(page->xD4, 2, 0);
    page->xDC->vt->f20(page->xDC, 2, 0);
    page->xD8->vt->f20(page->xD8, 2, 0);
}
