#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_00390590[];

extern void func_00484098(u8 *);
extern void func_00488870(u8 *, f32, f32, f32, f32);
extern void func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, void *, s32);
extern void func_L01_005BAEC0(u8 *, u8 *, s32, f32, f32);
extern void func_0047BC38(u8 *, s32);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_L01_0056E7F8(u8 *);
extern void moby_pool_release(u8 *);
extern void func_L01_005A8928(u8 *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);

// In state 0: sets up the moby's parameters (vars+0xE0..+0x114, +0x348..+0x37E), picks state 13 or
// 14 (vars[0x460] set, by vars[0x461]) or 15 after three setup calls, and stores two random
// values at vars+0x494 and +0x498. Returns 1, or 0 outside state 0.
s32 func_L01_003D64F0(u8 *moby) {
    u8 *pvars;
    s32 n;
    u128 pos;
    f32 big;
    f32 zero;

    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0xAC);
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        moby[0x64] = 0;
    }
    big = 1.5f;
    func_00484098(moby);
    zero = 0.0f;
    func_00488870(moby, 0.7f, 0.1f, 0.8f, big);
    func_004888E0(moby, 0.027777778f, 0.027777778f, 0.4166667f, 0.8333334f, zero, zero, 0.8333334f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, D_00390590, 0);
    *(f32 *)(pvars + 0x100) = zero;
    *(f32 *)(pvars + 0x104) = zero;
    *(s32 *)(pvars + 0xF0) |= 0x20302;
    *(f32 *)(pvars + 0x114) = 15.0f;
    func_L01_005BAEC0(pvars + 0x3E0, moby + 0x10, 0x8000, 1.0f, 4.0f);
    *(s16 *)(pvars + 0x6C) = 1;
    *(s16 *)(pvars + 0x6A) = 1;
    func_0047BC38(moby, 0x10);
    n = *(s32 *)(pvars + 0x34C);
    if (n <= 0) {
        n = 1;
    }
    pvars[0x378] = 20;
    pvars[0x37A] = 14;
    *(f32 *)(pvars + 0x35C) = 0.2f;
    pvars[0x37E] = 0;
    *(s32 *)(pvars + 0x34C) = n;
    *(f32 *)(pvars + 0x348) = (f32)n;
    pvars[0x350] = pvars[0x350] == 0 ? 1 : pvars[0x350];
    func_L01_005B0B70(moby, 0xC, -1, 5, -1, 0xFFFF, 0xFFFF, 0xB, -1);
    *(f32 *)(pvars + 0xE4) = big;
    *(s32 *)(pvars + 0xE8) = 4;
    pvars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    if (pvars[0x460] != 0) {
        func_L01_0056E7F8(moby);
        if (pvars[0x461] == 0) {
            func_L01_005A8928(moby);
            moby_set_state(moby, 0xE, -1);
        } else {
            moby_set_state(moby, 0xD, -1);
        }
    } else {
        func_L01_0056E7F8(moby);
        moby_pool_release(moby);
        func_L01_005A8928(moby);
        moby_set_state(moby, 0xF, -1);
    }
    pos = *(u128 *)(moby + 0x10);
    *(u128 *)(pvars + 0x4F0) = 0;
    *(s32 *)(pvars + 0x4A0) = 0;
    *(s32 *)(pvars + 0x4A4) = 0;
    *(s32 *)(pvars + 0x4A8) = 0;
    *(u128 *)(pvars + 0x4E0) = pos;
    *(f32 *)(pvars + 0x494) = rand_range_signed(10.0f, 30.0f);
    *(f32 *)(pvars + 0x498) = rand_range(3.7f, 4.3f);
    return 1;
}
