#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef unsigned int Quad __attribute__((mode(TI)));
extern void func_L00_00710C48(u8 *);
extern void func_00484098(u8 *);
extern s32 func_00488870(u8 *, f32, f32, f32, f32);
extern s32 func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, u64 *, u64 *);
extern void func_L01_005BAEC0(u8 *, u8 *, s32, f32, f32);
extern void func_0047BC38(u8 *, s32);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056E7F8(u8 *);
extern void func_L01_005A8928(u8 *);
extern void moby_pool_release(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern u64 D_00397060[];
extern s32 current_level;
extern s32 current_mission;

/* Initializes an NPC moby while it is in state 0: motion limits, collision, health, state and
   home position. Returns 1, or 0 when it was already set up. */
s32 func_L01_0043A0B8(u8 *moby)
{
    u8 *vars;
    s32 count;
    Quad position;

    if (moby[0x20]) return 0;
    vars = *(u8 **)(moby + 0xAC);
    func_L00_00710C48(moby);
    func_00484098(moby);
    func_00488870(moby, 0.7f, 0.1f, 0.8f, 1.5f);
    func_004888E0(moby, 0.00444444455f, 0.00444444455f, 0.0583333373f, 0.091666669f, 0.0f, 0.0f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, D_00397060, NULL);
    *(f32 *)(vars + 0x104) = 1.25f;
    *(u32 *)(vars + 0xF0) |= 0x302;
    *(f32 *)(vars + 0x100) = 0.75f;
    *(f32 *)(vars + 0x114) = 15.0f;
    func_L01_005BAEC0(vars + 0x3E0, moby + 0x10, 0x8300, 1.0f, 4.0f);
    *(s16 *)(vars + 0x6C) = 1;
    *(s16 *)(vars + 0x6A) = 1;
    func_0047BC38(moby, 0x10);
    count = *(s32 *)(vars + 0x34C);
    if (count <= 0) count = 1;
    vars[0x37E] = 0;
    *(s32 *)(vars + 0x34C) = count;
    vars[0x378] = 20;
    vars[0x37A] = 14;
    *(f32 *)(vars + 0x35C) = 0.5f;
    *(f32 *)(vars + 0x348) = (f32)count;
    vars[0x350] = vars[0x350] ? vars[0x350] : 1;
    func_L01_005B0B70(moby, 10, -1, 2, 7, 0xFFFF, 0xFFFF, -1, -1);
    *(f32 *)(vars + 0xE4) = 1.5f;
    *(s32 *)(vars + 0xE8) = 4;
    vars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    *(s8 *)(vars + 0x2B8) = -1;
    if (vars[0x460]) {
        func_L01_0056E7F8(moby);
        if (!vars[0x461]) {
            func_L01_005A8928(moby);
            moby_set_state(moby, 12, -1);
        } else {
            moby_set_state(moby, 11, -1);
        }
    } else {
        func_L01_0056E7F8(moby);
        moby_pool_release(moby);
        func_L01_005A8928(moby);
        moby_set_state(moby, 13, -1);
    }
    position = *(Quad *)(moby + 0x10);
    *(Quad *)(vars + 0x4D0) = 0;
    *(s32 *)(vars + 0x4A0) = 0;
    *(s32 *)(vars + 0x4A4) = 0;
    *(s32 *)(vars + 0x4A8) = 0;
    *(Quad *)(vars + 0x4C0) = position;
    *(f32 *)(vars + 0x494) = rand_range_signed(10.0f, 30.0f);
    *(f32 *)(vars + 0x4B4) = rand_range(3.7f, 4.3f);
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    if ((current_level == 1 || current_level == 21) && current_mission == 20)
        *(s16 *)(moby + 0x32) = 0x100;
    return 1;
}
