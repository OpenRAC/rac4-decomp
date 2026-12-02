/* PAL SCES_532.85 near miss.
 * SIZE 400/364. The compiler hoists the direction vector and duplicates the condition, expanding the stack frame.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004E4F90 nonmatching/pal/l15_control_level/func_L15_004E4F90.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L13_004DE108(u8 *);
extern void func_00474E58(u8 *, u8 *, s32, u128, u128, f32);
extern s32 D_00222794;
s32 D_002227E0 = 0;
extern f32 D_002237A0[];
extern s16 *D_00288C20[];

/* Walk the object's id list and count entries that are not in state 6, pinging the near ones. */
s32 func_L15_004E4F90(u8 *obj) {
    u8 *state;
    s32 index;
    u16 *p;
    s32 count;
    u128 dir;

    state = *(u8 **)(obj + 0xAC);
    index = *(s32 *)(state + 0x270);
    p = D_00288C20[index];
    count = 0;
    dir = __builtin_pcpyld(__builtin_pextlw((u128)0x3F800000, (u128)0), __builtin_pextlw((u128)0, (u128)0));
    if ((index & 0xFF) != 0xFF && !(D_002227E0 < index) && p != 0) {
        do {
            u8 *ent;

            ent = (u8 *)((u32)D_00222794 + ((*p & 0x7FFF) << 8));
            if (ent == 0)
                break;
            if (func_L13_004DE108(ent) == 0) {
                if (*(f32 *)(ent + 0x18) < D_002237A0[2] - 10.0f)
                    func_00474E58(ent, obj, 0x800, *(u128 *)(obj + 0x10), dir, 1000.0f);
                count++;
            }
            p += 1;
            index = *(s32 *)(state + 0x270);
            if ((index & 0xFF) == 0xFF)
                break;
            if (D_002227E0 < index)
                return count;
            if (p == 0)
                return count;
        } while ((s16)p[-1] >= 0 || p == D_00288C20[index]);
    }
    return count;
}
