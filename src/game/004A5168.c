#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_005049B8(s32 handle, u32 value);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_00505AD8(s32 a);
extern s32 func_00505B20(void);
extern s8 D_003D14A8[];
extern u8 D_307B58[];

// Sets up the timer record for slot arg0 and shows the remaining time as h:m:s.
void func_004A5168(s32 arg0, s32 arg1, s32 arg2) {
    s32 s3;
    s32 s1;
    s32 q1;
    s32 r1;
    s32 hours;
    s32 mins;

    s3 = func_00505B20();
    func_00505AD8(arg0);
    s1 = arg0 * 0xEC;
    *(s32 *)(D_307B58 + s1) |= 4;
    *(f32 *)(D_307B58 + s1 + 0xD8) = 2.0f;
    q1 = arg2 / 60;
    r1 = arg2 - q1 * 60;
    hours = q1 / 60;
    mins = q1 - hours * 60;
    func_0011D920((s8 *)(D_307B58 + s1 + 0x70), D_003D14A8, hours, mins, (r1 * 100) / 60);
    func_00505238(0xE0007, arg1);
    func_00504F68(0xE0007, 1);
    func_00505328(0xE0007, 0x80D0D0D0);
    func_005049B8(0xE0007, 0x40000000);
    func_00504F68(0xE0008, 1);
    func_00505328(0xE0008, 0x8020F0F0);
    func_005049B8(0xE0008, 0x40000000);
    func_00505AD8(s3);
}
