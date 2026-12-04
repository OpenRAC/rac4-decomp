/* PAL SCES_532.85 near miss.
 * SIZE 220/224. The hit lookup receives a mask and checks the record owner.
 * Address scheduling and the branches for a missing hit entity differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_005090A0 nonmatching/pal/l01_dreadzone_station/func_L01_005090A0.c --diff
 */
#include "pal/moby_hit_lookup.h"
#include "pal/moby_class.h"

/* Scale a weapon hit's float when its moby class is one of the four station ids. */
void func_L01_005090A0(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    u8 index = object[0x2C];
    s32 mask = *(s32 *)(state + 0x2F8);
    u8 *hit;
    u8 *moby;
    s16 classId;

    if (index == 0xFF) {
        hit = NULL;
    } else if ((&D_002424C0[0] + index)->moby == object) {
        hit = func_004756A8__pal(object, mask, 0);
    } else {
        hit = NULL;
    }
    if (hit == NULL) {
        return;
    }
    moby = *(u8 **)(hit + 0x20);
    if (moby == NULL) {
        return;
    }
    classId = ((PalMobyClassView *)moby)->classId;
    if (classId == 0x1087 || classId == 0x108C) {
        *(f32 *)(hit + 0x2C) *= 0.66f;
    }
    moby = *(u8 **)(hit + 0x20);
    classId = ((PalMobyClassView *)moby)->classId;
    if (classId == 0x20AB || classId == 0x20E3) {
        *(f32 *)(hit + 0x2C) *= 0.2f;
    }
}
