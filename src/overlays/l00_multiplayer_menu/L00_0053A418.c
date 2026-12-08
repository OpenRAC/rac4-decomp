/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004FE608 */

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern s32 D_004A3054;
extern Type1 D_00476F88[];

/* Finds the value of the range that holds arg0 (scaled by 64 unless bit 1 of arg1 is set). */
s32 func_L00_0053A418(s32 arg0, s32 arg1) {
    s32 key = (arg1 & 2) ? arg0 : arg0 << 6;
    s32 found = -1;
    s32 i = 0;

    if (i < D_004A3054) {
        do {
            if (D_00476F88[i].f8 >= key) {
                if (key < D_00476F88[i].f4) {
                    break;
                }
                if (!(D_00476F88[i].fC & 1)) {
                    return D_00476F88[i].f0;
                }
                found = i;
            }
            i++;
        } while (i < D_004A3054);
    }
    if (found != -1) {
        return D_00476F88[found].f0;
    }
    return 0;
}
