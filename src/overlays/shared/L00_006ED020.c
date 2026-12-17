#include "common.h"

extern s32 func_L00_006F3958(void *object);

s64 func_L00_006ED020(u8 *arg0) {
    s64 r;
    s32 v;
    s32 t;

    if (*(s32 *)(arg0 + 0x2EE0) != 0)
        return 0;
    r = 0;
    if (!(*(f32 *)(arg0 + 0x2E20) <= 0.0f)) {
        t = *(s32 *)(arg0 + 0x25CC);
        if (t == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 ||
            t == 0x7A || t == 0x7B || t == 0x7E || t == 0x7F ||
            t == 0x94)
            goto done;
        if (t == 0x99)
            goto done;
        if (func_L00_006F3958(arg0) != 0)
            goto done;
        v = !*(u32 *)(arg0 + 0x2EF4); r = v;
    }
done:
    return r;
}
