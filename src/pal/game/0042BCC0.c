#include "vu0.h"

extern s32 D_0021DE40;
extern u8 *func_0046C1F0(s32, s32);
s32 D_0021E8D0 = 0;
s32 D_0021E8D4 = 0;

u8 *func_0042BCC0(u8 *arg0, vu0_q arg1, s32 arg2, f32 f0, s32 arg3, s32 arg4, s32 arg5) {
    u8 *parent;
    s32 lastTick;
    s32 tick;
    s32 resetCount;
    u8 *object;
    u8 *model;
    f32 scale;
    f32 halfScale;
    u8 *data;
    u8 *parent1;
    u8 *parent2;
    u8 *parent3;
    u8 *parent4;
    u8 *parent5;
    u8 *parent6;
    u8 *parent7;
    u8 *parent8;
    vu0_q position;
    s32 count;
    s32 currentTick;
    s32 nextCount;

    lastTick = D_0021E8D4;
    tick = D_0021DE40;
    resetCount = (tick < lastTick);
    if (resetCount) {
        D_0021E8D0 = 0;
    }
    object = func_0046C1F0(0x1897, 32);
    if (object != NULL) {
        model = *(u8 **)(object + 0x24);
        scale = *(f32 *)(model + 0x24);
        *(s32 *)(object + 0x98) = 0;
        *(u8 *)(object + 0x30) = *(u16 *)(object + 0x32) = 255;
        halfScale = (scale * 0.5f);
        data = *(u8 **)(object + 0xAC);
        *(f32 *)(object + 0x70) = halfScale;
        parent = (parent1 = *(u8 **)(arg0 + 0xB8)) == NULL      ? arg0
                 : (parent2 = *(u8 **)(parent1 + 0xB8)) == NULL ? parent1
                 : (parent3 = *(u8 **)(parent2 + 0xB8)) == NULL ? parent2
                 : (parent4 = *(u8 **)(parent3 + 0xB8)) == NULL ? parent3
                 : (parent5 = *(u8 **)(parent4 + 0xB8)) == NULL ? parent4
                 : (parent6 = *(u8 **)(parent5 + 0xB8)) == NULL ? parent5
                 : (parent7 = *(u8 **)(parent6 + 0xB8)) == NULL ? parent6
                 : (parent8 = *(u8 **)(parent7 + 0xB8)) == NULL ? parent7
                                                                : parent8;
        *(u8 **)(object + 0xB8) = parent;
        *(u8 *)(object + 0x20) = 0;
        position = *(vu0_q *)(arg0 + 0x10);
        *(vu0_q *)(object + 0x10) = position;
        *(s32 *)(data + 0x4) = arg4;
        *(vu0_q *)(data + 0x10) = arg1;
        *(f32 *)(data) = f0;
        *(u16 *)(data + 0x8) = arg3;
        *(u16 *)(data + 0xA) = arg5;
        *(s32 *)(data + 0xC) = 0;
        count = D_0021E8D0;
        currentTick = D_0021DE40;
        nextCount = (count + 1);
        D_0021E8D4 = currentTick;
        D_0021E8D0 = nextCount;
    }
    return object;
}
