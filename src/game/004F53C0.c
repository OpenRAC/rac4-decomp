#include "common.h"
#include "names/game_data.h"

extern void func_004E4DF0(s32);
extern void func_004E5070(s32, s32, s32, s32, s32, s32);
extern void func_004E4FA0(void);
extern s32 joint_pool_entry_count;
extern s32 D_0023ABAC[];

s32 pending_tip_id = 0;

/* Plays the cinematic numbered `pending_tip_id` (func_004E4DF0), clears `joint_pool_entry_count`, then calls
 * func_004E5070 with the 0x2C0000-byte block that ends at D_0023ABAC, and func_004E4FA0. */
void func_004F53C0(void) {
    func_004E4DF0(pending_tip_id);
    joint_pool_entry_count = 0;
    func_004E5070(0, 0, 0, 0, D_0023ABAC[0] - 0x2C0000, 0x2C0000);
    func_004E4FA0();
}
