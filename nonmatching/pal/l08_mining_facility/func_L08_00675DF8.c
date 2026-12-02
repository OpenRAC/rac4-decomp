/* PAL SCES_532.85 near miss.
 * SIZE 280/288. The opening guard is one branch sequence shorter than the retail body.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_00675DF8 nonmatching/pal/l08_mining_facility/func_L08_00675DF8.c --diff
 */
#include "common.h"

extern void *D_00288AA0[];
extern s32 D_00222760;
extern s32 D_00222714;
extern void *func_0046DD08(s32 classId, s32 a, s32 b);

/* Walk the id list at D_00288AA0[id] and return 1 when a handler accepts it. */
s32 func_L08_00675DF8(s32 id) {
    void **slot;
    u16 *list;
    s32 low;
    s32 marker;
    u8 *mob;
    void *handler;
    s32 (*fn)(void *);

    if (id == -1) {
        return 0;
    }
    marker = 0xFF;
    low = id & 0xFF;
    slot = &D_00288AA0[id];
    list = *slot;
    if (low == marker) {
        return 0;
    }
    if (D_00222760 < id || list == NULL) {
        return 0;
    }
    for (;;) {
        mob = (u8 *)(D_00222714 + ((*list & 0x7FFF) << 8));
        if (mob == NULL) {
            return 0;
        }
        handler = func_0046DD08(*(s16 *)(mob + 0xBC), 0xC, 0x28);
        if (handler != NULL) {
            fn = *(s32 (**)(void *))((u8 *)handler + 0x14);
            if (fn(mob) != 0) {
                return 1;
            }
        }
        if (low == marker) {
            return 0;
        }
        list += 1;
        if (D_00222760 < id || list == NULL) {
            return 0;
        }
        if (*(s16 *)(list - 1) >= 0 || list == *slot) {
            continue;
        }
        return 0;
    }
}
