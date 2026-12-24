#include "common.h"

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
    char detail[0x13];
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

extern Net *D_002233A4;
extern u8 *D_00220D14;
extern s32 D_001723BC[];
extern u8 D_0021F464;
s32 D_002215CC = 0;
extern Profile D_001DFD70[];
extern char D_004BF4F0[];
extern char *func_0011A9EC(char *, char *);
extern char *func_0011AFC8(char *, const char *, s32);
extern s32 func_0011AB04(char *);
extern s32 func_0045E038(s32);
extern s32 func_L00_005D6FC8(void);
extern s32 func_L00_007086B0(char *, s32);
extern s32 func_L00_007087E8(char *, s32);
extern void func_L00_00708980(void);
extern void func_L00_00708CF0(void);
extern s32 func_L00_00708EB8(char *, char *, void *, s32);
extern u32 func_L00_00708F70(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 func_L00_00719B80(u8 *, s32, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
extern s32 func_L00_00765A68(Who *);
extern s32 func_L00_0077A350(u8 *, void *, s32);

#define SETTEXT(it, id) (it)->vt->fE8((it), func_0045E038(id))

/* Loads a saved profile into the multiplayer menu: asks which slot, fetches the online profile, saves it
 * under a name the player may type, then removes that profile from the list. ok is not read behind the second loop;
 * the disc has the test for that arm, and func_L00_007089A8 reads it after the same loop. */
void func_L00_00754460(Menu *menu, s32 slot, s32 ask)
{
    char name[0x80];
    Who *who = D_002233A4->x34;
    u8 *list = D_002233A4->x64;
    u8 *dialog = D_00220D14;
    s32 done;
    s32 ok;
    s32 i;
    s32 reply;

    if (ask) {
        if (D_001723BC[0]) {
            reply = func_L00_00719A28(dialog, func_0045E038(0x1255), func_0045E038(0x1925), 0x103, 0, 0, 0.6f, 0);
        } else {
            reply = func_L00_00719A28(dialog, func_0045E038(0x1255), func_0045E038(0x1031), 0x103, 0, 0, 0.6f, 0);
        }
    } else {
        reply = func_L00_00719A28(dialog, func_0045E038(0x1255), func_0045E038(0x1031), 0x103, 0, 0, 0.6f, 0);
    }
    done = 0;
    if (reply == 1) {
        if (D_001723BC[0]) {
            done = 1;
        } else if (ask) {
            s32 id = 0;

            SETTEXT(menu->xD0, 0xF6A);
            menu->xD4->vt->f20(menu->xD4, 1, 0);
            menu->xDC->vt->f20(menu->xDC, 1, 0);
            menu->xD8->vt->f20(menu->xD8, 1, 0);
            ok = func_L00_007086B0(D_004BF4F0, 0x2757);
            if (ok) {
                {
                    Entry entry;

                    if (func_L00_0077A350(list, &entry, 1) > 0) {
                        func_0011A9EC(name, entry.name);
                        id = entry.id;
                    } else {
                        ok = 0;
                    }
                }
                if (ok && func_L00_007087E8(name, id)) {
                    SETTEXT(menu->xD0, 0xF76);
                    if (!func_L00_00765A68(who)) {
                        func_L00_00708980();
                    } else if (ask) {
                        SETTEXT(menu->xD0, 0xF96);
                        if (func_L00_00708F70(slot)) {
                            done = 1;
                            if (func_L00_00719A28(dialog, func_0045E038(0xF62), func_0045E038(0x1946), 0x103, 0, 0, 0.6f, 0) == 1) {
                                char title[0x10];
                                char detail[0x10];

                                func_0011AFC8(title, D_001DFD70[slot].name, 0x10);
                                title[0xF] = 0;
                                if (D_001DFD70[slot].flags & 1) {
                                    func_0011AFC8(detail, D_001DFD70[slot].detail, 0xF);
                                } else {
                                    u8 entered;

                                    do {
                                        entered = 1;
                                        if (func_L00_00719B80(dialog, func_0045E038(0x1183), detail, 0, 0x10, 0, 0, 0, 1) == 2 ||
                                            func_0011AB04(detail) == 0) {
                                            if (func_L00_00719A28(dialog, 0, func_0045E038(0x1B9E), 0x14, 0, 0, 0.6f, 0) == 0x10) {
                                                ok = 0;
                                            } else {
                                                entered = 0;
                                            }
                                        }
                                    } while (!entered);
                                }
                                if (func_L00_00708EB8(title, detail, name, id)) {
                                    done = 1;
                                } else {
                                    done = func_L00_00719A28(dialog, func_0045E038(0x1255), func_0045E038(0x1947), 0x103, 0, 0, 0.6f, 0) == 1;
                                }
                            } else {
                                func_L00_00708980();
                                if (func_L00_00719A28(dialog, func_0045E038(0x1255), func_0045E038(0x3432), 0x103, 0, 0, 0.6f, 0) != 1) {
                                    done = 0;
                                }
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
        func_L00_00708CF0();
    }
    if (done && func_L00_005D6FC8() == 1) {
        for (i = slot; i < 5; i++) {
            *(D_001DFD70 + i) = *(D_001DFD70 + i + 1);
        }
        D_001DFD70[5].xDC = 0;
        func_L00_007647B0(0x68);
        D_0021F464 = 1;
        D_002215CC = 6;
    }
    menu->xD4->vt->f20(menu->xD4, 2, 0);
    menu->xDC->vt->f20(menu->xDC, 2, 0);
    menu->xD8->vt->f20(menu->xD8, 2, 0);
}
