#include "common.h"
#include "names/levels.h"

extern void *func_L00_005EAC30(void *);
extern void func_L00_005EB6C0(void *, s32);
extern void func_L00_0066CC68(s32, s32);
extern void moby_ground_lightning_update(void *, s32, void *, s32, s32, s32, s32, s32);
extern s32 D_222B20;

/* Counts down the counter at +0x26 of the object's record. While use is set and the counter is
   positive it calls `moby_ground_lightning_update`, otherwise it ends the state; returns whether the counter
   is still positive. */
s32 func_L01_005A0CF8(s32 object, s32 use, s32 arg2) {
    u8 *record;
    s32 still_active;

    record = func_L00_005EAC30((void *)object);
    still_active = 0;
    if (record != NULL) {
        if (*(s16 *)(record + 0x26) > 0) {
            *(s16 *)(record + 0x26) = (s16)(*(u16 *)(record + 0x26) - 1);
        }
        if (use != 0 && *(s16 *)(record + 0x26) > 0) {
            moby_ground_lightning_update(&D_222B20, object, record + 0x40, arg2, 10, 20, 0x7F7F2000, 1);
        } else {
            func_L00_005EB6C0((void *)object, 0);
            func_L00_0066CC68(2, object);
        }
        still_active = *(s16 *)(record + 0x26) > 0;
    }
    return still_active;
}
