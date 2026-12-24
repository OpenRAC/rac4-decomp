/* cflags: -mvu0-use-vf0-vf1 */
#include "common.h"
#include "vu0.h"

extern u8 *D_00222550;
extern vu0_q D_00245440[4];
extern void func_L00_00601788(void);

/* Resets the matrix, marks every slot that is not marked yet and refreshes them when there was one. */
s32 func_L00_00603358(void) {
    vu0_q saved[1];
    vu0_q axis;
    s32 changed, i;

    axis = vu0_rotated_axis();
    D_00245440[0] = D_00245440[2] = vu0_zero_q();
    saved[0] = axis;
    D_00245440[3] = axis;
    D_00245440[1] = axis;

    if (D_00222550) {
        *(s32 *)(D_00222550 + 0x304C) = 0;
        changed = 0;
        for (i = 0; i < *(s32 *)(D_00222550 + 0x3014); i++) {
            u16 *slot = (u16 *)(i * 0x20 + *(s32 *)(D_00222550 + 0x3018));

            if ((*(u8 *)(slot + 1) ^ 1) & 1) {
                slot[1] |= 1;
                changed = 1;
            }
        }
        if (changed) {
            func_L00_00601788();
            return 1;
        }
    }
    return 1;
}
