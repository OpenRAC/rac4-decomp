#include "common.h"
#include "vu0.h"

extern void func_0046D258(u8 *obj, s32 flag, void *out);

void func_00427768(u8 *obj, u8 *out)
{
    u8 *info = *(u8 **)(obj + 0xAC);
    u8 *p = *(u8 **)(info + 0x54);
    vu0_q buf;
    s32 a;
    s32 b;

    if (p == NULL || p[0x266D] == 0) {
        return;
    }
    b = p[0x31CE];
    a = p[0x31CD];
    if (b == 3) {
        a += 2;
    } else {
        a++;
    }
    a %= 256;
    b = (b + 1) % 4;
    *(s32 *)(out + 0xC) = (a << 8) | b;
    if (out[3] != 8) {
        return;
    }
    func_0046D258(obj, 0, &buf);
    vec_unpack((f32 *)(out + 0x1C), *(vu0_q *)(info + 0x30));
    vec_unpack((f32 *)(out + 0x10), buf);
}
