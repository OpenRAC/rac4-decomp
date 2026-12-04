/* cflags: @divpad */
#include "common.h"

extern u8 *D_003660F8[10];
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_00223EC0;

extern s32 func_L01_0050C478(u8 *);
extern s32 func_L01_0050BEF0(u8 *);
extern void func_L01_00598028(void *, f32, f32, f32);
extern void func_00487920(u8 *);
extern void func_L01_0050D128(u8 *, s32, s32, s32);

void func_L01_0050C010(u8 *self) {
    u8 *vars = *(u8 **)(self + 0xAC);
    u8 *m;
    s32 st;
    s32 i;
    f32 num;
    f32 den;
    f32 ratio;

    if (func_L01_0050C478(self) != 0) {
        return;
    }
    if (*(u16 *)(self + 0x6A) < 0xFFFF) {
        *(u16 *)(self + 0x6A) += 1;
    }
    st = self[0x20];
    if (st != 0x14 && st != 0x16 && st != 0x15) {
        func_L01_00598028(self, 40.0f, -1.0f, 0.0f);
        func_00487920(self);
    } else {
        func_L01_00598028(self, 0.0f, -1.0f, 0.0f);
    }
    if (*(f32 *)(vars + 0x6CC) - *(f32 *)(vars + 0x280) > 150.0f && func_L01_0050BEF0(self) != 0) {
        for (i = 0; i < 6; i++) {
            m = ((u8 **)(vars + 0x6B0))[i];
            if (m != 0 && *(s16 *)(m + 0xBC) == 0x2689 && m[0x20] != 0xFE) {
                if (m[0x20] != 0xFD) {
                    func_L01_0050D128(self, 0x13, -1, 0);
                    *(s32 *)(vars + 0x6A8) = 1;
                }
            }
        }
    }
    if (*(s32 *)(vars + 0x614) != 0 || self[0x20] == 0x12 || self[0x20] == 0x13 || self[0x20] == 0x14 ||
        self[0x20] == 0x16 || self[0x20] == 0x15) {
        *(s16 *)(vars + 0x2AA) = 4;
    }
    if (*(s32 *)(vars + 0x834) != 0) {
        return;
    }
    if (*(f32 *)(D_003660F8[0] + 0x2E20) <= 0.0f) {
        num = *(f32 *)(vars + 0x280);
        den = (f32)*(s32 *)(vars + 0x284);
        ratio = num / den;
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1 && *(f32 *)(D_003660F8[1] + 0x2E20) <= 0.0f) {
            if (ratio < 0.95f) {
                D_00223EC0++;
                *(s32 *)(vars + 0x834) = 1;
            }
        } else if (D_0021E8A4 != 0 || D_0021E8A8 != 1) {
            if (ratio < 0.95f) {
                D_00223EC0++;
                *(s32 *)(vars + 0x834) = 1;
            }
        }
    }
}
