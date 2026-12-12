#include "common.h"

#include "vu0.h"

extern void func_L00_005DE048(void *, s32, void *);

// Advance the extension's page/slot counters into a packed word, and for kind 8 copy two positions.
void func_L01_003F59B8(u8 *arg0, u8 *arg1) {
    u8 *ext;
    u8 *data;
    s32 a;
    s32 b;
    vu0_q buf;

    ext = *(u8 **)(arg0 + 0xAC);
    data = *(u8 **)(ext + 0x54);
    if (data == 0 || data[0x266D] == 0) {
        return;
    }
    a = data[0x31CD];
    b = data[0x31CE];
    if (b == 3) {
        a += 2;
    } else {
        a += 1;
    }
    a %= 256;
    b = (b + 1) % 4;
    *(s32 *)(arg1 + 0xC) = (a << 8) | b;
    if (arg1[3] == 8) {
        func_L00_005DE048(arg0, 0, &buf);
        vec_unpack((f32 *)(arg1 + 0x1C), *(vu0_q *)(ext + 0x30));
        vec_unpack((f32 *)(arg1 + 0x10), buf);
    }
}
