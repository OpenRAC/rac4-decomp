#include "common.h"

extern void func_L00_005E0E78();
extern u8 D_0026CD00[];
extern u8 *D_0026CD40[];

s32 D_0021EAB0 = 0;

// Visit one of 32 slots per call: run the handler on its object when eligible, then advance the cursor.
void func_L00_005E0ED0(void) {
    u8 *p;

    if (D_0026CD00[D_0021EAB0] != 0) {
        p = D_0026CD40[D_0021EAB0];
        if (p != 0) {
            if (p[0x31] == 0 || (p[0x20] & 0x80)) {
                func_L00_005E0E78(p);
            }
        }
    }
    D_0021EAB0++;
    if (D_0021EAB0 == 0x20) {
        D_0021EAB0 = 0;
    }
}
