#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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

extern s32 D_002234A4;
extern void *mp_menu_manager;
typedef struct { u8 pad0[0x3E]; u8 x3E; u8 pad3F[0x1E0 - 0x3F]; } Region;
extern Region mp_profiles[];
extern char D_L00_004BF5F0[];
extern char D_L00_004BF618[];
extern Slot D_001E0CF0[];
extern char *libc_strcpy(char *, char *);
extern s32 func_0045E850(s32 arg0);
extern s32 func_L00_0070C470(s32 arg0, s32 arg1);
extern s32 func_L00_0070C5A8(s32 arg0, s32 arg1);
extern void func_L00_0070C6F0(void);
extern s32 func_L00_0070C718(s32, s32);
extern s32 func_L00_0071D890(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void mp_web_manager_ensure(u8 *arg0);
extern void mp_web_manager_destroy();
extern s32 func_L00_0075A9F8(s32 unused0, u8 *arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0075AAC8(void *arg0, s32 arg1);
extern s32 func_L00_0075ACB0();
extern s32 func_L00_007697C0(s32);
extern s32 func_L00_0077F558(void *arg0);
extern s32 func_L00_0077F730(u8 *arg0, s32 arg1, s32 arg2);

/* Loads the chosen profile: fetches the profile list, asks for confirmation when the entry has a
   saved login, and shows an error dialog on failure. On success it starts the online connection
   and moves to the next menu. */
void func_L00_0075A450(Menu *page, s32 slot, s32 online) {
    char name[0x80];
    Entry entries[2];
    char buf[0x100];
    u8 *card = *(u8 **)((u8 *)D_002234A4 + 0x64);
    s32 profile_id = 0;
    s32 entry_index;
    s32 result;
    s32 i;
    s32 t;
    void *ctx;

    page->xD4->vt->f20(page->xD4, 1, 0);
    page->xDC->vt->f20(page->xDC, 1, 0);
    page->xD8->vt->f20(page->xD8, 1, 0);
    page->xD0->vt->fE8(page->xD0, func_0045E850(0xF6A));
    result = func_L00_0070C470((s32)((&mp_profiles[slot])->x3E == 1 ? D_L00_004BF5F0 : D_L00_004BF618), 0x2760);
    if (result != 0) {
        i = func_L00_0077F730(card, (s32)entries, 2);
        if (i > 0) {
            entry_index = 0;
            if (entry_index < i) {
                if (func_L00_0075A9F8((s32)page, entries[entry_index].x2BC, (s32)buf, 0x100) != 0) {
                    ctx = mp_menu_manager;
                    t = func_0045E850(0x3290);
                    if (func_L00_0071D890(ctx, t, func_0045E850(0x3433), 3, 0, 0, 0, 0.6f) == 1) {
                        mp_web_manager_ensure(mp_menu_manager);
                        if (func_L00_0075AAC8(page, (s32)buf) != 0) {
                            result = func_L00_0075ACB0(page);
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
        } else {
            result = 0;
        }
        if (result == 0) {
            func_L00_0077F558(*(void **)((u8 *)D_002234A4 + 0x64));
            ctx = mp_menu_manager;
            t = func_0045E850(0x12CF);
            func_L00_0071D890(ctx, t, func_0045E850(0xF78), 4, 0, 0, 0, 0.6f);
        } else if (func_L00_0070C5A8((s32)name, profile_id) != 0) {
            page->xD0->vt->fE8(page->xD0, func_0045E850(0xF76));
            if (func_L00_0070C718(slot, online) == 0) {
                page->xD0->vt->fE8(page->xD0, func_0045E850(0xF79));
                func_L00_0070C6F0();
            } else {
                if (*(u8 *)(*(u8 **)((u8 *)D_002234A4 + 0x34) + 0x28) == 0) {
                    func_L00_007697C0(0x1E);
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x15;
                } else {
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 2;
                }
                *(u8 *)(*(u8 **)((u8 *)D_002234A4 + 0x38) + 8) = 0;
                for (i = 0; i < 11; i++) {
                    D_001E0CF0[i].x0 = -1;
                    D_001E0CF0[i].x4 = 0;
                    D_001E0CF0[i].x8 = 0;
                }
            }
        }
    }
    page->xD4->vt->f20(page->xD4, 2, 0);
    page->xDC->vt->f20(page->xDC, 2, 0);
    page->xD8->vt->f20(page->xD8, 2, 0);
}
