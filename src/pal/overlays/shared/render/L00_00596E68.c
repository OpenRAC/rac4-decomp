#include "common.h"
extern void func_L00_0059ACB0(void);
extern void func_L00_00607228(u8 *entry);
extern void func_00490878(void);
extern void func_L00_00679700(void);
extern s32 D_L00_0021E7B0;
extern u8 *D_L00_00343E78[];

/* Ends a frame's draw: when a global flag is set it makes one call, otherwise it makes a call
   for the object at +0x2F00 of each of ten records; then it makes a last draw call and updates
   rumble. */
void func_L00_00596E68(void) {
    s32 i;
    u8 **p;
    u8 *e;
    if (D_L00_0021E7B0 != 0) {
        func_00490878();
    } else {
        p = D_L00_00343E78;
        e = *p;
        for (i = 0; i < 10; i++) {
            if (e != 0) {
                e = *(u8 **)(e + 0x2F00);
                if (e != 0) {
                    func_L00_00607228(e);
                }
            }
            e = *++p;
        }
    }
    func_L00_00679700();
    func_L00_0059ACB0();
}
