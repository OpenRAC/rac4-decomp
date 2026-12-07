#include "common.h"

extern s32 *D_0021DDA4;
extern u8 *D_0021DDCC;
extern u8 D_0021E6FA;
extern u8 D_0021DD2C;
s32 D_0021F3F8 = 0;
u8 D_0021F428 = 0;

extern void func_001634F0(f32 fparg0);
extern s32 func_005D6FC8(void);
extern void func_L00_0061E178(void);
extern void func_L00_0061E1C0(s32 arg0);
extern s32 func_L00_0061F220(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void func_L00_0061F928(s32 arg0);
extern void func_L00_00626838(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void func_L00_0066B1A8(void);

void func_L00_0065B4F8(void) {
    s32 i;
    s32 s;
    s32 j;

    i = 0;
    func_L00_0061E178();
    if (*D_0021DDA4 > 0) {
        do {
            func_L00_0061E1C0(i);
            i++;
        } while (i < *D_0021DDA4);
    }
    func_L00_0061E1C0(4);
    func_L00_0066B1A8();
    func_001634F0(0.0f);
    if (*(s32 *)(D_0021DDCC + 0x1A0) != 0) {
        D_0021F3F8 = 0x708;
    }
    if (--D_0021F3F8 <= 0) {
        D_0021F3F8 = 0;
        D_0021E6FA = 1;
    } else {
        D_0021E6FA = 0;
    }
    if (func_005D6FC8() == 3) {
        D_0021F428 = 1;
    }
    if (D_0021F428 != 0) {
        s = func_L00_0061F220(0);
        if (s == func_L00_0061F240(0)) {
            func_L00_0061F928(0);
            for (j = 0; j < 5; j++) {
                if (func_L00_006268E8(j) != 0) {
                    func_L00_00626838(j);
                }
            }
            D_0021F428 = 0;
            D_0021DD2C = 1;
        }
    }
}
