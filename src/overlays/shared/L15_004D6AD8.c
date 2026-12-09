#include "common.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s32 D_0021DDB8;
extern s16 D_24788C[];

/* Re-arms the timer at +0x218 with a random pick and stamps both time fields from D_0021DDB8 when the gate is open. */
void func_L15_004D6AD8(u8 *arg0) {
    u8 *obj;
    s32 t;
    s32 r;

    obj = *(u8 **)(arg0 + 0xAC);
    t = D_0021DDB8;
    if ((t - 0x708) >= *(s32 *)(obj + 0x230)) {
        if ((t - 0x384) >= *(s32 *)(obj + 0x21C)) {
            if (D_24788C[0] == 0) {
                r = func_L15_004D6800((s32 *)(obj + 0x234), 4, 0x2B15, 0x2B3D, 0x2B31, 0x2B33);
                *(s32 *)(obj + 0x218) = r;
                if (r >= 0) {
                    *(s32 *)(obj + 0x230) = D_0021DDB8;
                    *(s32 *)(obj + 0x21C) = D_0021DDB8;
                    func_L00_005C9638(*(s16 *)(obj + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
                }
            }
        }
    }
}
