#include "common.h"
#include "names/levels.h"

void func_00633050(s32);
void func_006330A8(s32);
s32 func_L00_005C88C0();
s32 func_L00_00678C08(s32);
s32 func_L00_00678C58(s32);
s32 func_L00_00678CA8(s32);
s32 vendor_unlock_progress_get_for_rewards();
void func_L01_00633018(s32);
void unlock_flags_grant(s32);
void func_L01_00633070(s32);

/* Grant each item id listed in an 8-byte record the player does not have yet. */
void reward_items_grant(u8 *item_ids) {
    s32 t3, t6;
    if (item_ids[0] != 0 && func_L00_00678C08(item_ids[0]) == 0) unlock_flags_grant(item_ids[0]);
    if (item_ids[1] != 0 && func_L00_00678CA8(item_ids[1]) == 0) func_L01_00633070(item_ids[1]);
    if (item_ids[2] != 0 && func_L00_00678CA8(item_ids[2]) == 0) func_L01_00633070(item_ids[2]);
    t3 = item_ids[3];
    if (vendor_unlock_progress_get_for_rewards() < t3) func_006330A8(item_ids[3]);
    if (item_ids[4] != 0 && func_L00_00678C58(item_ids[4]) == 0) func_L01_00633018(item_ids[4]);
    if (item_ids[5] != 0 && func_L00_005C88C0() != 0) func_00633050(item_ids[5]);
    t6 = item_ids[6];
    if (vendor_unlock_progress_get_for_rewards() < t6 && func_L00_005C88C0() != 0) func_006330A8(item_ids[6]);
    if (item_ids[7] != 0 && func_L00_00678CA8(item_ids[7]) == 0 && func_L00_005C88C0() != 0) func_L01_00633070(item_ids[7]);
}
