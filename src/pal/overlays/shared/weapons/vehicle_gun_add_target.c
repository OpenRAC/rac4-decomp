#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    char _p0[0x1F6];
    u8 f1F6;
    char _p1F7[0x230 - 0x1F7];
    s32 targets[12];
    char _p260[0x267 - 0x260];
    u8 f267;
} VehicleGunPvars;

extern s32 D_0021E8A4;

/* Puts id in the last free one of the 12 (6 when D_0021E8A4 is 1) slots at 0x230; 0 if already there
   with f267 set, if no slot is free, or, in mode 1, if the used slots reach f1F6. */
s32 vehicle_gun_add_target(void *arg0, VehicleGunPvars *obj, s32 id) {
    s32 count;
    s32 free;
    s32 used;
    s32 i;

    if (id == 0) {
        return 0;
    }

    count = 12;
    if (D_0021E8A4 == 1) {
        count = 6;
    }
    free = -1;
    used = 0;
    for (i = 0; i < count; i++) {
        if (obj->targets[i] == id && obj->f267 != 0) {
            return 0;
        }
        if (obj->targets[i] == 0) {
            free = i;
        } else {
            used++;
        }
    }
    if (free < 0) {
        return 0;
    }
    if (D_0021E8A4 == 1 && used >= obj->f1F6) {
        return 0;
    }
    obj->targets[free] = id;
    return 1;
}
