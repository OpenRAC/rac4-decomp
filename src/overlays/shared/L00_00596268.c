#include "common.h"

extern s32 D_0021E730;
extern u8 *D_00343E78[];
extern void func_00490878(void);
extern void func_L00_00607228(u8 *);
extern void func_L00_00676090(void);
extern void func_L00_0059A0B0(void);

void func_L00_00596268(void) {
    if (D_0021E730 != 0) {
        func_00490878();
    } else {
        u8 **p = D_00343E78;
        u8 *o = D_00343E78[0];
        s32 i;

        for (i = 9; i >= 0; i--) {
            if (o != 0) {
                o = *(u8 **)(o + 0x2F00);
                if (o != 0) {
                    func_L00_00607228(o);
                }
            }
            o = *++p;
        }
    }
    func_L00_00676090();
    func_L00_0059A0B0();
}
