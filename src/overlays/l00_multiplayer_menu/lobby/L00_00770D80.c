#include "common.h"

typedef struct IgnoreList IgnoreList;
struct IgnoreList {
    u8 f0;
    s32 f4;
    u8 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 f1C;
    char _p1D[0x7];
    u8 f24;
};

/* Initializes the ignore list object's fields and returns it. */
IgnoreList *func_L00_00770D80(IgnoreList *ignore) {
    ignore->f0 = 0;
    ignore->f4 = -1;
    ignore->f8 = 0;
    ignore->fC = -1;
    ignore->f10 = -1;
    ignore->f14 = 0;
    ignore->f18 = 0;
    ignore->f1C = 0;
    ignore->f24 = 0;
    return ignore;
}
