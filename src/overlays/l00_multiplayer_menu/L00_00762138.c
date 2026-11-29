#include "common.h"

extern void func_L00_00764958(s32, s32,s32, s32,s32, s32,s32, s32);
/* Selects five menu style values and forwards them with the current flags. */
void func_L00_00762138(u8 *p, s32 flag, s32 a, s32 b, s32 c) {
    s32 state = *(s32 *)(p + 0x240);
    s32 d = flag ? 0x1A : 7;
    s32 e = flag ? 0x1B : 8;
    s32 f = flag ? 0x19 : 6;
    s32 g = flag ? 0x18 : 5;
    s32 h = flag ? 0x16 : 3;
    func_L00_00764958(a, b, c, state | d, state | e, state | f, state | g, state | h);
}
