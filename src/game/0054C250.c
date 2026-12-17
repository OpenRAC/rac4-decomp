#include "common.h"

extern s32 D_00355320[];
extern void func_0054D3A8(void);
extern s32 func_004534D0(void *);
extern void func_004F50D0(f32);

s32 func_0054C250(s32 arg0) {
    s32 *record;
    s32 result = 0;
    s32 one = 1;
    func_0054D3A8();
    record = D_00355320;
    switch (record[0x14 / 4]) {
    case 0:
        if (func_004534D0(record + 0x10 / 4) != 0) {
            record[0x14 / 4] = one;
            record[0x10 / 4] = 0x1E;
        }
        func_004F50D0(1.0f);
        break;
    case 1:
        if (func_004534D0(record + 0x10 / 4) != 0) {
            record[0x14 / 4] = 2;
            record[0x10 / 4] = 0x12C;
        }
        func_004F50D0((f32)record[0x10 / 4] / 30.0f);
        break;
    case 2:
        if (func_004534D0(record + 0x10 / 4) != 0) {
            record[0x14 / 4] = 3;
            record[0x10 / 4] = 0x1E;
        }
        func_004F50D0(0.0f);
        break;
    case 3:
        if (arg0 != 0) {
            result = func_004534D0(record + 0x10 / 4) ? one : 0;
        }
        func_004F50D0(1.0f - (f32)record[0x10 / 4] / 30.0f);
        break;
    }
    return result;
}
