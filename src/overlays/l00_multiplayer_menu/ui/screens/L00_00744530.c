#include "common.h"

typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } T14;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30; } T13;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C; } T12;

typedef s32 (*Fn)();

typedef struct {
    u8 p0[0x88];
    Fn f88;
    u8 p8C[4];
    Fn f90;
    u8 p94[0x10];
    Fn fA4;
    Fn fA8;
    u8 pAC[0x80];
    s32 (*f12C)(void *, s32, ...);
} Type2;

typedef struct {
    u8 p0[0x58];
    Type2 *f58;
} Type3;

typedef struct {
    u8 p0[0xB8];
    s32 w[0x1E];
    Type3 *f130;
} Type1;

/* Hands the item at +0x130 of the game rules screen the list of rows that belong to the chosen
   game mode, keeping its current selection. */
void func_L00_00744530(Type1 *menu) {
    Type3 *list;
    s32 mode;
    s32 selected;
    s32 scroll;

    mode = ((Type3 *)menu->w[0])->f58->fA8((Type3 *)menu->w[0]);
    selected = menu->f130->f58->fA8(menu->f130);
    scroll = menu->f130->f58->f90(menu->f130);
    if (mode == 0) {
        list = menu->f130;
        list->f58->f12C(list, 0xE, (T14){
            menu->w[0], menu->w[1], menu->w[3], menu->w[4],
            menu->w[5], menu->w[6], menu->w[7], menu->w[8],
            menu->w[9], menu->w[10], menu->w[11], menu->w[12],
            menu->w[13], menu->w[14]
        });
    } else if (mode == 1) {
        list = menu->f130;
        list->f58->f12C(list, 0xE, (T14){
            menu->w[0], menu->w[1], menu->w[3], menu->w[4],
            menu->w[5], menu->w[6], menu->w[7], menu->w[8],
            menu->w[2], menu->w[22], menu->w[23], menu->w[24],
            menu->w[25], menu->w[26]
        });
    } else if (mode == 2) {
        list = menu->f130;
        list->f58->f12C(list, 0xC, (T12){
            menu->w[0], menu->w[1], menu->w[3], menu->w[4],
            menu->w[5], menu->w[6], menu->w[7], menu->w[8],
            menu->w[2], menu->w[27], menu->w[28], menu->w[29]
        });
    } else if (mode == 3) {
        list = menu->f130;
        list->f58->f12C(list, 0xD, (T13){
            menu->w[0], menu->w[1], menu->w[3], menu->w[4],
            menu->w[5], menu->w[6], menu->w[7], menu->w[8],
            menu->w[2], menu->w[18], menu->w[19], menu->w[20],
            menu->w[21]
        });
    } else if (mode == 4) {
        list = menu->f130;
        list->f58->f12C(list, 0xC, (T12){
            menu->w[0], menu->w[1], menu->w[3], menu->w[4],
            menu->w[5], menu->w[6], menu->w[7], menu->w[8],
            menu->w[2], menu->w[15], menu->w[16], menu->w[17]
        });
    }
    menu->f130->f58->fA4(menu->f130, selected);
    menu->f130->f58->f88(menu->f130, scroll);
}
