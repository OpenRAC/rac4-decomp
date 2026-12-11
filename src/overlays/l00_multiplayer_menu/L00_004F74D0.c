/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
    char _p18[0x1C - 0x18];
    s32 f1C;
} Type1;

s32 func_00505FF8(s32, s32);
s32 func_L00_004F7340(Type1 *arg0);

s64 func_L00_004F74D0(Type1 *arg0, s32 arg1, s64 arg2, s32 *arg3) {
    s64 var_s3 = 1;

    switch (arg1) {
    case 1:
    case 0x80:
        var_s3 = 1;
        break;
    case 0x68:
        func_L00_004F7340(arg0);
        arg0->f1C = *arg3;
        arg0->f10 = (arg2 & 1) ? 1 : 0;
        arg0->fC = 1;
        break;
    case 0x69:
        var_s3 = -1;
        if (arg0->fC != 0) {
            if (arg3 != 0) {
                *arg3 = arg0->f1C;
            }
            var_s3 = arg0->f1C;
        }
        break;
    case 8:
        var_s3 = arg0->f10;
        break;
    case 9:
        arg0->f10 = (arg2 & 1) ? 1 : 0;
        break;
    case 0x66:
        var_s3 = func_00505FF8(arg0->f1C, arg2);
        break;
    case 0xB:
    case 0xC:
        break;
    case 3:
    case 0x85:
    case 0xA:
    case 0xD:
        var_s3 = 0;
        break;
    default:
        var_s3 = 0;
        break;
    }
    return var_s3;
}
