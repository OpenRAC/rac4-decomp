/* cflags: -G16 */
#include "common.h"

typedef struct {
    u8 flag;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[3];
} Slot18;

extern Slot18 D_L41_00375B50[][4];
extern s32 D_L41_00381550[];
extern f32 D_L41_00381568[];
extern s32 func_L00_005C8380(s32);
extern s32 func_00505AD8(s32);
extern s32 func_00505B20(void);
extern void func_L00_0069D408(s32, s32);
extern s32 func_L00_006A0070(s32, f32, f32);
extern void func_L41_0040EC70(s32);

s32 D_L41_00221360[4] = {6, 9, 8, 7};
s32 D_L41_00221388[4] = {0, 0, 0, 0};

/* Reset all four rows for this slot, then restore the previous selection. */
void func_L41_0040F068(s32 index)
{
    Slot18 *row;
    s32 *addp = D_L41_00221360;
    s32 saved;
    s32 which;
    s32 i;
    f32 scale;
    s32 base;

    saved = func_00505B20();
    func_00505AD8(index);
    which = func_L00_005C8380(index);
    row = D_L41_00375B50[index];
    scale = 1.33333f;
    i = 3;
    do {
        base = D_L41_00381550[which];
        row->flag = 0;
        row->f4 = 0;
        row->f8 = 0;
        row->fC = 0;
        row->f10 = 0;
        row->f14 = 0;
        func_L00_0069D408(base + *addp, 0x80D0D0D0);
        func_L00_006A0070(D_L41_00381550[which] + *addp, D_L41_00381568[which], D_L41_00381568[which] * scale);
        row += 1;
        addp += 1;
        i -= 1;
    } while (i >= 0);
    D_L41_00221388[index] = 0;
    func_L41_0040EC70(index);
    func_00505AD8(saved);
}
