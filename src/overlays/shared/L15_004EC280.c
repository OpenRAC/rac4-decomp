/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_L00_005C83A0(void);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L15_004EC300(void);
s32 D_00222170 = 0;
extern s32 D_0021E6D4[];
extern s32 D_0021E6D8[];
extern s32 D_0021E6BC[];
extern s32 D_0021E7B4[];
extern s32 D_222500[];

/* Resets the shared state globals, or hands the stored object to the state helper. */
void func_L15_004EC280(s32 arg0) {
    s32 v;

    if (arg0 != 0) {
        func_L15_004EC300();
        func_L01_00591BD8((u8 *)D_00222170, 7, -1);
    } else {
        v = 1;
        if (D_0021E6D4[0] == 0) {
            if ((D_0021E6D8[0] ^ 1) == 0) {
                v = 0x15;
            }
        }
        D_222500[0] = v;
        D_0021E6BC[0] = 1;
        D_0021E7B4[0] = 0;
    }
    func_L00_005C83A0();
}
