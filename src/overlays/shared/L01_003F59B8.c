#include "common.h"
#include "vu0.h"

extern void func_L00_005DE048(void *, s32, void *);

/* Pack the next counter/phase word into the packet, and for type 8 unpack two vec3 slots. */
void func_L01_003F59B8(void *arg0, u8 *arg1) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0xAC);
    u8 *s = *(u8 **)(p + 0x54);
    vu0_q vec;
    s32 a, b;

    if (s == 0 || s[0x266D] == 0) {
        return;
    }
    b = s[0x31CE];
    a = s[0x31CD];
    if (b == 3) {
        a += 2;
    } else {
        a += 1;
    }
    a %= 256;
    b = (b + 1) % 4;
    *(s32 *)(arg1 + 0xC) = (a << 8) | b;
    if (arg1[3] != 8) {
        return;
    }
    func_L00_005DE048(arg0, 0, &vec);
    vec_unpack((f32 *)(arg1 + 0x1C), *(vu0_q *)(p + 0x30));
    vec_unpack((f32 *)(arg1 + 0x10), vec);
}
