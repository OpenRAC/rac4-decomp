/* cflags: -G16 */
#include "common.h"

extern s32 D_00328950[16];
extern u8 D_00222020[16];
s32 D_00220A18 = 0;
s32 D_00220A1C = 0;

void func_004F5E80(s32 count, s32 *items, s32 value) {
    int i;

    for (i = 0; i < 16; i++) {
        if (i < count) {
            D_00328950[i] = items[i];
        } else {
            D_00328950[i] = -1;
        }
        D_00222020[i] = 0;
    }
    D_00220A1C = value;
    D_00220A18 = count;
}
