#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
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
    char name[0x80];
    s32 id;
    u8 pad128[0x3C0 - 0x128];
} Entry;

typedef struct {
    u8 pad0[0x1D];
    char name[0x10];
    char detail[0x11];
    u8 region;
    u8 pad3F;
    u8 flags;
    u8 pad41[0xDC - 0x41];
    u8 xDC;
    u8 padDD[0x1E0 - 0xDD];
} Profile;

typedef struct {
    s32 x0;
} Who;

typedef struct {
    u8 pad0[0x34];
    Who *x34;
    u8 pad38[0x64 - 0x38];
    u8 *x64;
} Net;

extern Net *D_002234A4;
extern u8 *mp_menu_manager;
extern s32 D_0017243C[];
extern u8 D_0021F50C;
s32 D_0022168C = 0;
extern Profile mp_profiles[];
extern char D_004BF5F0[];
extern char D_004BF618[];
extern char *libc_strcpy(char *, char *);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 libc_strlen(char *);
extern s32 func_0045E850(s32);
extern s32 func_L00_005D96A0(void);
extern s32 func_L00_0070C470(char *, s32);
extern s32 func_L00_0070C5A8(char *, s32);
extern void func_L00_0070C6F0(void);
extern void func_L00_0070CAD8(void);
extern s32 func_L00_0070CCA0(char *, char *, void *, s32);
extern u32 func_L00_0070CD58(s32);
extern s32 func_L00_0071D890(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 func_L00_0071D9E8(u8 *, s32, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_007697C0(s32);
extern s32 func_L00_0076AA78(Who *);
extern s32 func_L00_0077F730(u8 *, void *, s32);

#define SETTEXT(it, id) (it)->vt->fE8((it), func_0045E850(id))

/* Whether a list of count entries has one at index. */
static __inline__ s32 within(s32 index, s32 count) {
    return index < count;
}

/* Loads a saved profile into the multiplayer menu: asks which slot, fetches the online profile, saves it
 * under a name the player may type, then removes that profile from the list. The server is chosen by the profile's
 * region. ok is not read behind the second loop, but the disc has the test for that arm. */
void func_L00_00759290(Menu *menu, s32 slot, s32 ask)
{
    char name[0x80];
    Who *who = D_002234A4->x34;
    u8 *list = D_002234A4->x64;
    u8 *dialog = mp_menu_manager;
    s32 done;
    s32 ok;
    s32 i;
    s32 reply;

    if (ask) {
        if (D_0017243C[0]) {
            reply = func_L00_0071D890(dialog, func_0045E850(0x1255), func_0045E850(0x1925), 0x103, 0, 0, 0.6f, 0);
        } else {
            reply = func_L00_0071D890(dialog, func_0045E850(0x1255), func_0045E850(0x1031), 0x103, 0, 0, 0.6f, 0);
        }
    } else {
        reply = func_L00_0071D890(dialog, func_0045E850(0x1255), func_0045E850(0x1031), 0x103, 0, 0, 0.6f, 0);
    }
    done = 0;
    if (reply == 1) {
        if (D_0017243C[0]) {
            done = 1;
        } else if (ask) {
            s32 id = 0;

            SETTEXT(menu->xD0, 0xF6A);
            menu->xD4->vt->f20(menu->xD4, 1, 0);
            menu->xDC->vt->f20(menu->xDC, 1, 0);
            menu->xD8->vt->f20(menu->xD8, 1, 0);
            ok = func_L00_0070C470((mp_profiles + slot)->region == 1 ? D_004BF5F0 : D_004BF618, 0x2760);
            if (ok) {
                {
                    Entry entry;
                    s32 count;

                    if ((count = func_L00_0077F730(list, &entry, 1)) > 0 && within(0, count)) {
                        libc_strcpy(name, entry.name);
                        id = entry.id;
                    } else {
                        ok = 0;
                    }
                }
                if (ok && func_L00_0070C5A8(name, id)) {
                    SETTEXT(menu->xD0, 0xF76);
                    if (!func_L00_0076AA78(who)) {
                        func_L00_0070C6F0();
                    } else if (ask) {
                        SETTEXT(menu->xD0, 0xF96);
                        if (func_L00_0070CD58(slot)) {
                            s32 saved = 1;

                            if (func_L00_0071D890(dialog, func_0045E850(0xF62), func_0045E850(0x1946), 0x103, 0, 0, 0.6f, 0) == 1) {
                                char title[0x10];
                                char detail[0x10];

                                libc_strncpy(title, mp_profiles[slot].name, 0x10);
                                title[0xF] = 0;
                                if (mp_profiles[slot].flags & 1) {
                                    libc_strncpy(detail, mp_profiles[slot].detail, 0xF);
                                } else {
                                    u8 entered;

                                    do {
                                        entered = 1;
                                        if (func_L00_0071D9E8(dialog, func_0045E850(0x1183), detail, 0, 0x10, 0, 0, 0, 1) == 2 ||
                                            libc_strlen(detail) == 0) {
                                            if (func_L00_0071D890(dialog, 0, func_0045E850(0x1B9E), 0x14, 0, 0, 0.6f, 0) == 0x10) {
                                                ok = 0;
                                            } else {
                                                entered = 0;
                                            }
                                        }
                                    } while (!entered);
                                }
                                if (func_L00_0070CCA0(title, detail, name, id)) {
                                    done = 1;
                                } else {
                                    done = func_L00_0071D890(dialog, func_0045E850(0x1255), func_0045E850(0x1947), 0x103, 0, 0, 0.6f, 0) == 1;
                                }
                            } else {
                                func_L00_0070C6F0();
                                done = func_L00_0071D890(dialog, func_0045E850(0x1255), func_0045E850(0x3432), 0x103, 0, 0, 0.6f, 0) == 1 && saved;
                            }
                        } else {
                            done = 1;
                        }
                    }
                }
            }
        } else {
            done = 1;
        }
    }
    if (~who->x0) {
        SETTEXT(menu->xD0, 0xF79);
        func_L00_0070CAD8();
    }
    if (done && func_L00_005D96A0() == 1) {
        for (i = slot; i < 5; i++) {
            *(mp_profiles + i) = *(mp_profiles + i + 1);
        }
        mp_profiles[5].xDC = 0;
        func_L00_007697C0(0x68);
        D_0021F50C = 1;
        D_0022168C = 6;
    }
    menu->xD4->vt->f20(menu->xD4, 2, 0);
    menu->xDC->vt->f20(menu->xDC, 2, 0);
    menu->xD8->vt->f20(menu->xD8, 2, 0);
}
