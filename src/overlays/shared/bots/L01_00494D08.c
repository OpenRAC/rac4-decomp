#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_00494F80(void *);
extern s32 func_00495860(void *object);
extern void func_005A85F8(void *, s32, s32);
extern s32 func_005AF4B8(void *);
extern s32 func_L00_005BC9B8(void *);
extern void func_L00_005EB750(void *, s32);
extern void func_L00_005F15B8(s32 arg0);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L01_00495898(void *arg0);
extern s64 func_L01_004958F0(void *object);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A1B38();
extern s32 moby_handle_hit(void *);

// Per-object update: when func_L01_004958F0 succeeds, run the 0x458/0x45A checks; otherwise run the timed update and the cleanup.
void func_L01_00494D08(void *moby) {
    u8 *pvars;
    f32 old_health;
    s32 hit;
    u128 position;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    if (func_L01_004958F0(moby) != 0) {
        if (pvars[0x458] != 0 && pvars[0x45A] != 0 && func_00495860(moby) != 0) {
            func_00494F80(moby);
            func_L01_00495898(moby);
        }
    } else {
        old_health = *(f32 *)(pvars + 0x280);
        hit = moby_handle_hit(moby);
        func_L00_005EB750(moby, 0);
        if (hit == 0 && *(f32 *)(pvars + 0x280) < old_health) {
            func_L00_0066D220(0x14, 0, moby);
        }
        if ((u32)(*(u8 *)((u8 *)moby + 0x69) - 6) >= 2U) {
            if (func_005AF4B8(moby) != 0) {
                func_L01_00591BD8(moby, 0x13, 6);
            }
        }
        func_005A85F8(moby, 5, -1);
        func_L01_005A1B38(moby);
        func_L00_005F15B8((s32)moby);
        pvars[0x482] = 0;
        if (pvars[0x4D8] == 0 && *(s32 *)(pvars + 0x140) != 0) {
            position = *(u128 *)((u8 *)moby + 0x10);
            pvars[0x4D8] = 1;
            *(u128 *)(pvars + 0x490) = position;
        }
        func_L00_005BC9B8(pvars + 0x4D4);
    }
}
