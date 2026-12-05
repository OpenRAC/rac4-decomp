#include "common.h"

extern s32 func_004534D0(s32 *);
extern s32 func_004908D0();
typedef struct { u8 pad[0xA8]; u8 fA8[0x100]; } Type1;
extern Type1 D_00171D38;
extern s32 D_0021EDD4;

void func_00534C40(u8 *object) {
    s32 (*cb5)(void *, s32, s32, s32, s32);
    s32 (*cb1)(void *);
    s32 value;

    if (*(s16 *)(object + 0x3BA) == 0) {
        if ((*(s32 *)(*(s32 *)(object + 0x2F00) + 0x1A0) & func_004908D0(4, *(s32 *)(object + 0x2F10))) != 0) {
            if (func_004534D0((s32 *)(object + 0x2F9C)) != 0) {
                if (*(s32 *)(object + 0x370) > 0) {
                    if ((D_00171D38.fA8[*(s32 *)(object + 0x2F10)] != 2) ||
                        (*(s32 *)(object + 0x2318) == 5)) {
                        if (*(s32 *)(object + 0x25D4) != 0x14) {
                            cb1 = *(void **)(*(s32 *)(object + 0x14) + 0x50);
                            if (cb1(object) == 0) {
                                cb5 = *(void **)(*(s32 *)(object + 0x14) + 0x3C);
                                cb5(object, 1, 1, 0, 1);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(s32 *)(*(s32 *)(object + 0x2F00) + 0x1A0) & func_004908D0(4, *(s32 *)(object + 0x2F10))) == 0) {
        if (D_00171D38.fA8[*(s32 *)(object + 0x2F10)] != 0) {
            if (D_0021EDD4 == 1) {
                *(s32 *)(object + 0x2F9C) = 5;
            } else {
                *(s32 *)(object + 0x2F9C) = 0xA;
            }
        }
    }
}
