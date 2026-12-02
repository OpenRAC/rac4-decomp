/* PAL SCES_532.85 near miss.
 * BYTES 27/376. The float load and flag stores are scheduled differently, and the shift constant and slot pointer use exchanged registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_004B8CD0 nonmatching/pal/l08_mining_facility/func_L08_004B8CD0.c --diff
 */
#include "common.h"

extern s32 D_0021E714;
extern s32 D_00222714;
extern s32 D_0021EAD8;
extern s32 D_0021DE98;
extern u8 D_001F8878[];
extern s32 func_00474368(void *obj, s32 mode, s32 arg);

/* Mark six linked objects and choose an update mode from their ids. */
s32 func_L08_004B8CD0(u8 *obj) {
    u8 *state;
    s32 i;
    s32 *slot;
    s32 bits;
    s32 id;
    u8 *mob;
    s32 head;
    f32 copied;

    if (D_0021E714 == 1) {
        *(s32 *)(obj + 0x9C) |= 1;
        return 1;
    }
    if (obj[0x20] != 0) {
        return 0;
    }
    state = *(u8 **)(obj + 0xAC);
    if (state == NULL) {
        return 0;
    }
    obj[0x30] = 0xFF;
    *(u16 *)(obj + 0x32) = 0xFF;
    copied = *(f32 *)(obj + 0x18);
    *(f32 *)(state + 0x33C) = copied;
    i = 0;
    *(s32 *)(state + 0x340) = -1;
    slot = (s32 *)(state + 0x10);
    for (; i < 6; i++) {
        bits = *(s32 *)(state + 0xC);
        *(s32 *)(state + 0xC) = (1 << i) | bits;
        id = slot[0];
        mob = (u8 *)((id << 8) + D_00222714);
        mob[0x30] = obj[0x30];
        id = slot[0];
        mob = (u8 *)((id << 8) + D_00222714);
        *(u16 *)(mob + 0x32) = *(u16 *)(obj + 0x32);
        slot += 1;
    }
    if (D_0021EAD8 == 1) {
        if (D_001F8878[((D_0021DE98 - 1) % 20) * 0x304 + 0x15] == 0) {
            *(s32 *)(state + 0x344) = 0xFA;
        }
    }
    head = *(s32 *)state;
    if (head != -1) {
        func_00474368(obj, 1, -1);
    } else if (*(s32 *)(state + 4) != -1) {
        func_00474368(obj, 3, -1);
    } else {
        func_00474368(obj, 9, -1);
    }
    return 1;
}
