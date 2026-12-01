#include "common.h"

typedef struct Slot {
    u8 pad0[9];
    u8 x9;
    u8 padA[2];
} Slot;

extern s32 D_0021DE40;
extern s32 D_0021DE98;
extern s32 D_0021EC58;
extern u8 D_001F8878[];
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
u8 D_00221E14[4] = {0};
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_L01_004A8B18(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A92C8(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047DE20();
    s32 key;
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(4) != 0) {
        return;
    }
    if (vars[0x679] != 1) {
        return;
    }
    if (D_0021DE98 == 5 && D_0021EC58 == 6) {
        return;
    }
    key = (D_0021DE98 << 16) | D_0021EC58;
    id = -1;
    if (((Slot *)((D_0021DE98 - 1) % 20 * 0x304 + D_0021EC58 * 12 + D_001F8878))->x9 != 0) {
        id = func_L01_004A8B18(D_00221E14, 6, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA5, 0x2AAB);
    } else if (*(s32 *)(state + 0x34) == key) {
        id = func_L01_004A8B18(D_00221E14, 7, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA7, 0x2AA8, 0x2AAA);
    }
    vars[0x682] = 1;
    *(s32 *)(state + 0x34) = key;
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DE40;
        *(s32 *)(vars + 0x6D4) = id;
        func_0045DFC8(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
