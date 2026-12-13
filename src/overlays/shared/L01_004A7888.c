#include "common.h"

typedef struct Slot {
    u8 pad0[9];
    u8 x9;
    u8 padA[2];
} Slot;

extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern u8 D_001F87F0[];
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
u8 D_00221D64[4] = {0};
extern u8 *func_0047D4E8(void);
extern s32 func_00472560(s32);
extern s32 func_L01_004A70D8(void *, s32, ...);
extern void func_0045D7B0(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A7888(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047D4E8();
    s32 key;
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0024AD20[0] == 1 || D_0024AD4C[0] > 0) {
        return;
    }
    if (func_00472560(4) != 0) {
        return;
    }
    if (vars[0x679] != 1) {
        return;
    }
    if (D_0021DE10 == 5 && D_0021EBD8 == 6) {
        return;
    }
    key = (D_0021DE10 << 16) | D_0021EBD8;
    id = -1;
    if (((Slot *)((D_0021DE10 - 1) % 20 * 0x304 + D_0021EBD8 * 12 + D_001F87F0))->x9 != 0) {
        id = func_L01_004A70D8(D_00221D64, 6, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA5, 0x2AAB);
    } else if (*(s32 *)(state + 0x34) == key) {
        id = func_L01_004A70D8(D_00221D64, 7, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA7, 0x2AA8, 0x2AAA);
    }
    vars[0x682] = 1;
    *(s32 *)(state + 0x34) = key;
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DDB8;
        *(s32 *)(vars + 0x6D4) = id;
        func_0045D7B0(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
