#include "common.h"

s32 D_0021DCB0 = 0;
s32 D_0021DCF0 = 0;
s32 D_0021DD20 = 0;
s32 D_0021DCF8 = 0;
u32 D_0021D9C0__gp = 0;
extern u32 D_0021D9C0;
extern s32 D_0021D9C4;
extern s32 D_001C2000[];
extern long D_0021DD00;
extern s32 D_001C1FC0[];
extern char D_001A4878[];
extern char D_001A48A8[];
extern char D_001A47F0[];

extern void func_0011D5D8(char *);
extern s32 func_00159488(s32);
extern void func_00127438(u32 *, s32 *);
extern s32 func_0012A918(s32 *);
extern s32 func_00157F98(void);
extern void func_00126E20(s32);
extern void func_0012A718();

void func_001582A8(s32 a, s32 b, void (*cb)(s32, long), long arg) {
    D_0021DCB0 = 0;
    if (D_0021DCF0 != 0) {
        if (D_0021DD20 == 0) {
            func_0011D5D8(D_001A4878);
        }
        return;
    }
    if (func_00159488(1) == 1) {
        if (D_0021DD20 == 0) {
            func_0011D5D8(D_001A48A8);
        }
        return;
    }
    D_0021D9C0__gp = -1u;
    func_00127438(&D_0021D9C0, &D_0021D9C4);
    D_0021DCF8 = (s32)cb;
    D_001C2000[0] = a;
    D_001C2000[1] = b;
    D_0021DD00 = arg;
    while (func_0012A918(D_001C1FC0) != 0) {
        if (D_0021DD20 == 0) {
            func_0011D5D8(D_001A47F0);
        }
        func_00157F98();
        func_00126E20(0);
    }
    D_0021DCF0 = 1;
    func_0012A718(D_001C1FC0, 3, 1, D_001C2000, 8, &D_0021D9C0, 4, 0, 0);
}
