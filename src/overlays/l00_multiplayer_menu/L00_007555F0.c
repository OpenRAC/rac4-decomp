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

extern s32 D_002233A4;
extern void *D_00220D14;
extern char D_004BF4F0[];
extern Slot D_1E0C70[];
extern char *func_0011A9EC(char *, char *);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_007086B0(s32 arg0, s32 arg1);
extern s32 func_L00_007087E8(s32 arg0, s32 arg1);
extern void func_L00_00708980(void);
extern s32 func_L00_007089A8(s32, s32);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void func_L00_00719FD8(u8 *arg0);
extern void func_L00_0071A1D0();
extern s32 func_L00_00755B60(s32 unused0, u8 *arg1, s32 arg2, s32 arg3);
extern s32 func_L00_00755C30(void *arg0, s32 arg1);
extern s32 func_L00_00755E18();
extern s32 func_L00_007647B0(s32);
extern s32 func_L00_0077A178(void *arg0);
extern s32 func_L00_0077A350(u8 *arg0, s32 arg1, s32 arg2);

/* Multiplayer menu: fetch the profile list and load the selected entry, with confirmation dialogs. */
void func_L00_007555F0(Menu *arg0, s32 arg1, s32 arg2) {
    char name[0x80];
    Entry list[2];
    char buf[0x100];
    u8 *menu = *(u8 **)((u8 *)D_002233A4 + 0x64);
    s32 id = 0;
    s32 sel = 0;
    s32 result;
    s32 i;
    s32 t;
    void *ctx;

    arg0->xD4->vt->f20(arg0->xD4, 1, 0);
    arg0->xDC->vt->f20(arg0->xDC, 1, 0);
    arg0->xD8->vt->f20(arg0->xD8, 1, 0);
    arg0->xD0->vt->fE8(arg0->xD0, func_L00_005C9F50(0xF6A));
    result = func_L00_007086B0((s32)D_004BF4F0, 0x2757);
    if (result != 0) {
        if (func_L00_0077A350(menu, (s32)list, 2) > 0) {
            id = 1;
            if (func_L00_00755B60((s32)arg0, list[sel].x2BC, (s32)buf, 0x100) != 0) {
                ctx = D_00220D14;
                t = func_L00_005C9F50(0x3290);
                if (func_L00_00719A28(ctx, t, func_L00_005C9F50(0x3433), 3, 0, 0, 0, 0.6f) == id) {
                    func_L00_00719FD8(D_00220D14);
                    if (func_L00_00755C30(arg0, (s32)buf) != 0) {
                        result = func_L00_00755E18(arg0);
                    } else {
                        result = 0;
                    }
                    ((u8 *)D_00220D14)[0x5E] = 1;
                    func_L00_0071A1D0(D_00220D14);
                } else {
                    result = 0;
                }
            }
            func_0011A9EC(name, list[sel].xA4);
            id = list[sel].x124;
        } else {
            result = 0;
        }
        if (result == 0) {
            func_L00_0077A178(*(void **)((u8 *)D_002233A4 + 0x64));
            ctx = D_00220D14;
            t = func_L00_005C9F50(0x12CF);
            func_L00_00719A28(ctx, t, func_L00_005C9F50(0xF78), 4, 0, 0, 0, 0.6f);
        } else if (func_L00_007087E8((s32)name, id) != 0) {
            arg0->xD0->vt->fE8(arg0->xD0, func_L00_005C9F50(0xF76));
            if (func_L00_007089A8(arg1, arg2) == 0) {
                arg0->xD0->vt->fE8(arg0->xD0, func_L00_005C9F50(0xF79));
                func_L00_00708980();
            } else {
                if (*(u8 *)(*(u8 **)((u8 *)D_002233A4 + 0x34) + 0x28) == 0) {
                    func_L00_007647B0(0x1E);
                    *(s32 *)((u8 *)D_00220D14 + 0x118) = 0x15;
                } else {
                    *(s32 *)((u8 *)D_00220D14 + 0x118) = 2;
                }
                *(u8 *)(*(u8 **)((u8 *)D_002233A4 + 0x38) + 8) = 0;
                for (i = 0; i < 11; i++) {
                    D_1E0C70[i].x0 = -1;
                    D_1E0C70[i].x4 = 0;
                    D_1E0C70[i].x8 = 0;
                }
            }
        }
    }
    arg0->xD4->vt->f20(arg0->xD4, 2, 0);
    arg0->xDC->vt->f20(arg0->xDC, 2, 0);
    arg0->xD8->vt->f20(arg0->xD8, 2, 0);
}
