/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 34/236 (10 words differ).
 * First differing words at +0x38, +0x3C, +0x40, +0x44.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L08_004A1670 nonmatching/pal/l08_mining_facility/func_L08_004A1670.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[0xAC];
    s32 *links;
    u8 rest[0x50];
} Object;
extern Object *D_L08_00222714;
extern void func_00474368(void *, s32, s32);
s32 func_L08_004A1670(void *target, void *vec) {
    s32 *links = ((Object *)target)->links;
    union {
        vu0_q q;
        f32 x;
    } saved, root;
    vu0_q d;
    int i, id;
    if (!target)
        return 0;
    if (((u8 *)target)[0x20] == 2)
        goto found;
    {
        d = vu0_sub_xyz(((vu0_q *)target)[1], *(vu0_q *)vec);
        root.q = vu0_sqrt_x(&saved.q, vu0_sum_xy(vu0_square(d)));
        if (vu0_read_x(root.q) < 5.0f) {
            func_00474368(target, 2, -1);
            for (i = 0; i < 2; i++) {
                id = links[i + 1];
                if (id != -1)
                    **(s32 **)((u8 *)D_L08_00222714 + (id << 8) + 0xAC) = -1;
            }
        found:
            return (s32)&D_L08_00222714[links[0]];
        }
    }
    return (s32)target;
}
