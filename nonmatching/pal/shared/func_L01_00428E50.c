/* Not matched: PAL SCES_532.85.
 * Exact (check_func: MATCH), but only with func_L00_00724B70 declared unprototyped.
 * Retail passes 0x1D0000 in $a0, while src/overlays/shared/L00_00724B70.c defines
 * it `void (void)`, so the prototypes disagree.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00428E50 nonmatching/pal/shared/func_L01_00428E50.c --diff
 */
#include "common.h"

extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern s32 func_00506BA8(u32 id);
extern void func_L00_00724B70();
extern s32 func_00431308(u32 key);
extern s32 func_L00_006A0070(s32 handle, f32 a, f32 b);
extern s32 func_L00_0069D408(s32 handle, u32 value);
extern s32 func_00505040(u32 id, s32 enabled);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_00506E68(s32 handle, u32 value);
extern s32 func_00505B70(s32 index, s32 handle);

/* Selects the given context and, unless group 0x1D0000 already exists, creates it with its 20 entries, then restores the context. */
void func_L01_00428E50(s32 a0, s32 a1)
{
    s32 index;
    s32 i;

    index = func_00505B20();
    func_00505AD8(a1);
    if (func_00506BA8(0x1D0000) == 0) {
        func_L00_00724B70(0x1D0000);
        for (i = 0; i < 0x14; i++) {
            func_00431308(0x1D0001 + i);
            func_L00_006A0070(0x1D0001 + i, 0.05f, 0.05f * 1.33333f);
            func_L00_0069D408(0x1D0001 + i, 0x80D0D0D0);
            func_00505040(0x1D0001 + i, 1);
            func_00506000(0x1D0001 + i, 0);
            func_00506E68(0x1D0000, 0x1D0001 + i);
        }
        func_00505B70(4, 0x1D0000);
    }
    func_00505AD8(index);
}
