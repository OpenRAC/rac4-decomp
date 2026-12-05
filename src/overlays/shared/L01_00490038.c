#include "common.h"

extern s32 func_L01_0064E8F0(void *arg0);
extern u8 *D_222D14;

s32 func_L01_00490038(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    s32 result = 0;
    s32 *p;
    s32 i;
    s32 v;
    s32 ok;

    if (*(s32 *)(state + 0x48) != 0) {
        return 1;
    }
    i = 0;
    {
        s32 neg = -1;
        s32 one = 1;
        p = (s32 *)(state + 0x30);
        for (; i < 2; i++) {
            v = *p;
            result = (v != -1) ? one : result;
            ok = (v == neg) || (func_L01_0064E8F0(D_222D14 + (v << 8)) != 0);
            if ((u8)ok == 0) {
                return 0;
            }
            p++;
        }
    }
    i = 0;
    p = (s32 *)(state + 0x38);
    for (; i < 2; i++) {
        v = *p;
        result = (v != -1) ? 1 : result;
        ok = (v == -1) || (func_L01_0064E8F0(D_222D14 + (v << 8)) != 0);
        if ((u8)ok == 0) {
            return 0;
        }
        p++;
    }
    return result;
}
