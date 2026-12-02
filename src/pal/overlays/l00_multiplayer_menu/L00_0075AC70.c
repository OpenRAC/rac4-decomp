#include "common.h"

extern void func_0015A080(void);
extern void func_00138D70(s32 a);
extern void func_00466B58(void);
extern s32 func_L00_005DCE80(s32 a);
s32 D_0021DDF8 = 0;

s32 func_L00_0075AC70(void) {
    s32 zero = 0;
    func_0015A080();
    func_00138D70(0);
    func_00466B58();
    return ~func_L00_005DCE80(D_0021DDF8) < zero;
}
