/* PAL version of func_L00_0065B4F8: frame counts for 50 Hz. */
#include "common.h"

extern s32 *D_0021DE2C;
extern u8 *D_0021DE54;
extern u8 D_L00_0021E77A;
extern u8 D_L00_0021DDB4;
s32 D_0021F4A0 = 0;
u8 D_0021F4D0 = 0;
extern void func_001634F0(f32 fparg0);
extern s32 func_L00_005D6FC8(void);
extern void func_L00_0061E178(void);
extern void func_00497580__pal(s32 arg0);
extern s32 func_004985B0(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void func_00498D80__pal(s32 arg0);
extern void func_0049FC68(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void func_004E17B8(void);

void func_L00_0065E8D0(void) {
    s32 i;
    s32 s;
    s32 j;

    i = 0;
    func_L00_0061E178();
    if (*D_0021DE2C > 0) {
        do {
            func_00497580__pal(i);
            i++;
        } while (i < *D_0021DE2C);
    }
    func_00497580__pal(4);
    func_004E17B8();
    func_001634F0(0.0f);
    if (*(s32 *)(D_0021DE54 + 0x1A0) != 0) {
        D_0021F4A0 = 0x5DC;
    }
    if (--D_0021F4A0 <= 0) {
        D_0021F4A0 = 0;
        D_L00_0021E77A = 1;
    } else {
        D_L00_0021E77A = 0;
    }
    if (func_L00_005D6FC8() == 3) {
        D_0021F4D0 = 1;
    }
    if (D_0021F4D0 != 0) {
        s = func_004985B0(0);
        if (s == func_L00_0061F240(0)) {
            func_00498D80__pal(0);
            for (j = 0; j < 5; j++) {
                if (func_L00_006268E8(j) != 0) {
                    func_0049FC68(j);
                }
            }
            D_0021F4D0 = 0;
            D_L00_0021DDB4 = 1;
        }
    }
}
