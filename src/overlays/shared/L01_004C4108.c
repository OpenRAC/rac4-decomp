#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_0039F488[];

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
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);

// In state 0: sets up the moby's parameters (vars+0xF0..+0x114, +0x348..+0x37E, +0xE0..+0xE8),
// picks state 1 if vars[0x460] is set, else runs three setup calls and picks state 3; keeps
// vars+0x494 unless it is -1 (then a random 10..30), and stores two random values. Returns 1,
// or 0 outside state 0.
s32 func_L01_004C4108(u8 *moby) {
    u8 *vars;
    s32 n;
    f32 t;
    f32 r;

    if (moby[0x20] != 0) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        moby[0x64] = 0;
    }
    func_00484098(moby);
    func_00488870(moby, 1.0f, 0.4f, 1.0f, 2.0f);
    func_004888E0(moby, 0.004166667f, 0.004166667f, 0.033333335f, 0.083333336f, 0.0f, 0.0f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, D_0039F488, 0);
    *(s32 *)(vars + 0xF0) |= 0x102;
    *(f32 *)(vars + 0x100) = 0.75f;
    *(f32 *)(vars + 0x104) = 1.25f;
    *(f32 *)(vars + 0x114) = 15.0f;
    func_L01_005BAEC0(vars + 0x3E0, moby + 0x10, 0x8000, 1.0f, 4.0f);
    func_0047BC38(moby, 8);
    n = *(s32 *)(vars + 0x34C) < 2 ? 15 : *(s32 *)(vars + 0x34C);
    vars[0x37E] = 0;
    vars[0x378] = 20;
    vars[0x37A] = 14;
    *(s32 *)(vars + 0x34C) = n;
    *(f32 *)(vars + 0x35C) = 1.0f;
    *(f32 *)(vars + 0x348) = (f32)n;
    func_L01_005B0B70(moby, 2, -1, 2, 1, 0xFFFF, 0xFFFF, -1, -1);
    vars[0x2B1] = 1;
    *(s32 *)(vars + 0xE8) = 4;
    *(f32 *)(vars + 0xE4) = 1.5f;
    vars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    if (vars[0x460] != 0) {
        moby_set_state(moby, 1, -1);
    } else {
        func_L01_0056E7F8(moby);
        moby_pool_release(moby);
        func_L01_005A8928(moby);
        moby_set_state(moby, 3, -1);
    }
    t = *(f32 *)(vars + 0x494);
    *(u128 *)(vars + 0x4B0) = *(u128 *)(moby + 0x10);
    if (t != -1.0f) {
        r = t;
    } else {
        r = rand_range_signed(10.0f, 30.0f);
    }
    *(f32 *)(vars + 0x494) = r;
    *(s32 *)(vars + 0x49C) = rand_int(0, 1);
    *(f32 *)(vars + 0x498) = rand_range(1.7f, 2.3f);
    *(s16 *)(moby + 0x74) = 0;
    return 1;
}
