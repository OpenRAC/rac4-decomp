/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 340/372. The direction constant is hoisted into a saved register used for the position table in retail. The slot-clear branches also differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004E4E18 nonmatching/pal/l15_control_level/func_L15_004E4E18.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_00476ED0(void *);
extern void func_00474E58(u8 *, u8 *, s32, u128, u128, f32);
extern f32 D_002237A0[];

/* Count live slot entities, clear the dead ones, and record how many carry mark 0x2130. */
s32 func_L15_004E4E18(u8 *obj) {
    u8 *state;
    u8 **slot;
    s32 i;
    s32 special;
    s32 total;
    u128 dir;

    state = *(u8 **)(obj + 0xAC);
    slot = (u8 **)(state + 0x134);
    special = 0;
    total = 0;
    dir = __builtin_pcpyld(__builtin_pextlw((u128)0x3F800000, (u128)0), __builtin_pextlw((u128)0, (u128)0));
    for (i = 0; i < 32; i++, slot++) {
        u8 *ent;
        void *info;

        ent = *slot;
        if (ent == 0)
            continue;
        if (ent[0x20] == 0xFE) {
            *slot = 0;
            continue;
        }
        if (ent[0x20] == 0xFD) {
            *slot = 0;
            continue;
        }
        if (func_00476ED0(ent) == 0) {
            *slot = 0;
            continue;
        }
        info = func_00476ED0(ent);
        if ((*(s32 *)((u8 *)info + 4) & 0x100) != 0) {
            *slot = 0;
            continue;
        }
        if (*(f32 *)(*slot + 0x18) < D_002237A0[2] - 10.0f)
            func_00474E58(*slot, obj, 0x800, *(u128 *)(obj + 0x10), dir, 1000.0f);
        total++;
        if (*(s16 *)(ent + 0xBC) == 0x2130)
            special++;
    }
    *(s32 *)(state + 0x398) = special;
    return total;
}
