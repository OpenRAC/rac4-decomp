#include "battledome_effect_slot.h"

extern s32 D_00381550[];
extern s32 func_L00_0061E468(s32);
extern s32 func_00505AD8(s32);
extern s32 func_00505B20(void);
extern void func_L00_0069D4F0(s32, f32);

/* Writes one stride-12 row and, when the flag is clear, resets that slot's effect. */
void func_L41_0040DCA0(s32 index, s32 flag)
{
    u8 *flagp = &D_375CD0[index].flag;
    BattledomeEffectWord *scale = &D_375CD0[index].at4;
    s32 saved;
    s32 which;

    *flagp = (u8)flag;
    if (flag != 0)
        scale->value = 0.6f;
    else
        scale->bits = 0;
    D_375CD0[index].at8.bits = 0;
    if (flag != 0)
        return;
    saved = func_00505B20();
    func_00505AD8(index);
    which = func_L00_0061E468(index);
    func_L00_0069D4F0(D_00381550[which], 1.0f);
    func_00505AD8(saved);
}
