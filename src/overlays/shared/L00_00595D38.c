#include "common.h"

extern s32 D_00171D38[];
extern s8 D_0023BE91[];
extern s32 D_0022218C;
extern void func_00490878(void);
extern void func_L00_006772A0(void);
extern void func_L00_0059A0B0(void);
extern s32 func_00138D70(s32);

void func_L00_00595D38(void) {
    volatile s32 *reg = (volatile s32 *)0x10000800;
    s32 lim = D_00171D38[0] != 0 ? 0x2D00 : 0x2580;
    s32 t = *reg;

    if (lim < t && D_0023BE91[0] == 0) {
        func_00490878();
        func_L00_006772A0();
    }
    func_L00_0059A0B0();
    func_00138D70(0);
    D_0022218C++;
}
