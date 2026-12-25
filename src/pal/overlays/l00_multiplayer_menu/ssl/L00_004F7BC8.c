#include "common.h"

/* The menu event callback table (0xDC bytes, cleared by func_L00_004F7B80). */
typedef struct {
    void *f00;
    void *f04;
    void *f08;
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    void *f34;
    void *f38;
    void *f3C;
    void *f40;
    void *f44;
    void *f48;
    void *f4C;
    void *f50;
    void *f54;
    void *f58;
    void *f5C;
    void *f60;
    void *f64;
    void *f68;
    void *f6C;
    void *f70;
    void *f74;
    void *f78;
    void *f7C;
    void *f80;
    void *f84;
    void *f88;
    void *f8C;
    void *f90;
    void *f94;
    void *f98;
    void *f9C;
    void *fA0;
    void *fA4;
    void *fA8;
    void *fAC;
    void *fB0;
    void *fB4;
    void *fB8;
    void *fBC;
    void *fC0;
    void *fC4;
    void *fC8;
    void *fCC;
    void *fD0;
    void *fD4;
    void *fD8;
} EventCallbacks;

extern EventCallbacks D_00466800;

/* Install the callback for event id `event`; returns 0 for an unknown id. */
s32 func_L00_004F7BC8(s32 event, void *callback)
{
    s32 ret = 1;

    switch (event) {
    case 1:
        D_00466800.f00 = callback;
        break;
    case 2:
        D_00466800.f04 = callback;
        break;
    case 3:
        D_00466800.f08 = callback;
        break;
    case 4:
        D_00466800.f0C = callback;
        break;
    case 5:
        D_00466800.f10 = callback;
        break;
    case 6:
        D_00466800.f14 = callback;
        break;
    case 7:
        D_00466800.f18 = callback;
        break;
    case 8:
        D_00466800.f1C = callback;
        break;
    case 9:
        D_00466800.f20 = callback;
        break;
    case 10:
        D_00466800.f24 = callback;
        break;
    case 11:
        D_00466800.f28 = callback;
        break;
    case 12:
        D_00466800.f2C = callback;
        break;
    case 13:
        D_00466800.f30 = callback;
        break;
    case 14:
        D_00466800.f34 = callback;
        break;
    case 15:
        D_00466800.f38 = callback;
        break;
    case 16:
        D_00466800.f3C = callback;
        break;
    case 17:
        D_00466800.f40 = callback;
        break;
    case 18:
        D_00466800.f44 = callback;
        break;
    case 19:
        D_00466800.f48 = callback;
        break;
    case 21:
        D_00466800.f4C = callback;
        break;
    case 22:
        D_00466800.f50 = callback;
        break;
    case 31:
        D_00466800.f54 = callback;
        break;
    case 23:
        D_00466800.f58 = callback;
        break;
    case 24:
        D_00466800.f5C = callback;
        break;
    case 25:
        D_00466800.f60 = callback;
        break;
    case 26:
        D_00466800.f64 = callback;
        break;
    case 35:
        D_00466800.f6C = callback;
        break;
    case 36:
        D_00466800.f70 = callback;
        break;
    case 37:
        D_00466800.f74 = callback;
        break;
    case 38:
        D_00466800.f78 = callback;
        break;
    case 39:
        D_00466800.f7C = callback;
        break;
    case 27:
        D_00466800.f68 = callback;
        break;
    case 40:
        D_00466800.f80 = callback;
        break;
    case 41:
        D_00466800.f84 = callback;
        break;
    case 42:
        D_00466800.f88 = callback;
        break;
    case 43:
        D_00466800.f8C = callback;
        break;
    case 44:
        D_00466800.f90 = callback;
        break;
    case 45:
        D_00466800.f94 = callback;
        break;
    case 46:
        D_00466800.f98 = callback;
        break;
    case 47:
        D_00466800.f9C = callback;
        break;
    case 48:
        D_00466800.fA0 = callback;
        break;
    case 49:
        D_00466800.fA4 = callback;
        break;
    case 50:
        D_00466800.fA8 = callback;
        break;
    case 59:
        D_00466800.fAC = callback;
        break;
    case 28:
        D_00466800.fB0 = callback;
        break;
    case 33:
        D_00466800.fC0 = callback;
        break;
    case 32:
        D_00466800.fBC = callback;
        break;
    case 34:
        D_00466800.fC4 = callback;
        break;
    case 29:
        D_00466800.fB4 = callback;
        break;
    case 30:
        D_00466800.fB8 = callback;
        break;
    case 52:
        D_00466800.fC8 = callback;
        break;
    case 53:
        D_00466800.fCC = callback;
        break;
    case 51:
        D_00466800.fD0 = callback;
        break;
    case 54:
        D_00466800.fD4 = callback;
        break;
    case 55:
        D_00466800.fD8 = callback;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
