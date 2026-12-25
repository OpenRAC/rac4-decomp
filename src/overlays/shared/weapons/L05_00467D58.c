/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/weapons/L05_00468F80.c, with the US names. */
#include "common.h"

typedef struct {
    char _p0[0x1F6];
    u8 f1F6;
    char _p1F7[0x230 - 0x1F7];
    s32 f230[12];
    char _p260[0x267 - 0x260];
    u8 f267;
} Type1;

extern s32 D_0021E694;

/* Puts id in the last free one of the 12 (6 when D_0021E694 is 1) slots at 0x230; 0 if already there
   with f267 set, if no slot is free, or, in mode 1, if the used slots reach f1F6. */
s32 func_L05_00467D58(void *arg0, Type1 *obj, s32 id) {
    s32 count;
    s32 free;
    s32 used;
    s32 i;

    if (id == 0) {
        return 0;
    }

    count = 12;
    if (D_0021E694 == 1) {
        count = 6;
    }
    free = -1;
    used = 0;
    for (i = 0; i < count; i++) {
        if (obj->f230[i] == id && obj->f267 != 0) {
            return 0;
        }
        if (obj->f230[i] == 0) {
            free = i;
        } else {
            used++;
        }
    }
    if (free < 0) {
        return 0;
    }
    if (D_0021E694 == 1 && used >= obj->f1F6) {
        return 0;
    }
    obj->f230[free] = id;
    return 1;
}
