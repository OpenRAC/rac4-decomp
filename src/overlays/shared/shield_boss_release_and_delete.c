#include "common.h"
#include "names/levels.h"

extern void func_005D76A8(s32, s32, s32);
extern void func_L00_005DD4A0(void *);
extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_unit_disable(void *);

// Release the object at linked +0x520, run the three update calls and
// func_005D76A8, then run `moby_pool_release` when the +0x458 flag is clear, or
// func_L00_005DD4A0 when flag is zero.
void shield_boss_release_and_delete(void *object, s32 flag) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    void *callback = *(void **)(linked + 0x520);
    if (callback != 0) {
        func_L00_005DD4A0(callback);
        *(u32 *)(linked + 0x520) = 0;
    }
    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    func_005D76A8(0, 0x400, 0);
    if (*(u8 *)(linked + 0x458) == 0) {
        moby_pool_release(object);
    } else if (flag == 0) {
        func_L00_005DD4A0(object);
    }
}
