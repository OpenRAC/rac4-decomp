/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x80];
    f32 f80;
    u8 pad84[0x4];
    u8 f88;
} Sub3FEB40;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Sub3FEB40 *fAC;
} Arg3FEB40;

void func_L04_003FECB8(Arg3FEB40 *);
void func_00544548(Arg3FEB40 *, s32, s32);
void func_L04_003FED50(Arg3FEB40 *);
void func_L04_003FEF10(Arg3FEB40 *);

void func_L04_003FEB40(Arg3FEB40 *arg0) {
    Sub3FEB40 *sub;

    if (arg0->f20 == 0) {
        func_L04_003FECB8(arg0);
    }

    sub = arg0->fAC;
    switch (arg0->f20) {
        case 1:
            if (sub->f88 == 0) {
                func_00544548(arg0, 2, -1);
            }
            break;
        case 2:
            if (sub->f88 == 1) {
                func_00544548(arg0, 4, -1);
            } else {
                sub->f80 += 0.01f;
                if (sub->f80 >= 1.0f) {
                    sub->f80 = 1.0f;
                    func_00544548(arg0, 3, -1);
                }
                func_L04_003FED50(arg0);
            }
            break;
        case 3:
            if (sub->f88 == 1) {
                func_00544548(arg0, 4, -1);
            }
            break;
        case 4:
            if (sub->f88 == 0) {
                func_00544548(arg0, 2, -1);
            } else {
                sub->f80 -= 0.01f;
                if (sub->f80 <= 0.0f) {
                    sub->f80 = 0.0f;
                    func_00544548(arg0, 1, -1);
                }
                func_L04_003FED50(arg0);
            }
            break;
    }

    func_L04_003FEF10(arg0);
}
