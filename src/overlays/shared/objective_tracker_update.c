#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;
extern void *func_006658C0();
extern void func_L00_005DD4A0(void *);
extern s32 objective_tracker_init(void *arg0);
extern s32 objective_check_all_conditions(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void skill_point_complete_current_level();

// Release the object in states 0xF/0x23; otherwise update its sub-block at +0xAC from two func_006658C0 records.
void objective_tracker_update(u8 *arg0) {
    u8 *sub;
    u8 *p;

    if (current_level == 0xF || current_level == 0x23) {
        func_L00_005DD4A0(arg0);
        return;
    }
    sub = *(u8 **)(arg0 + 0xAC);
    if (objective_tracker_init(arg0) != 0) {
        return;
    }
    if (objective_check_all_conditions(arg0) != 0 || (current_level == 0x16 && *(s32 *)sub == 0x23)) {
        skill_point_complete_current_level(*(s32 *)sub);
        *(u16 *)(arg0 + 0x34) |= 2;
        moby_set_state_level(arg0, 2, -1);
    }
    *(f32 *)(sub + 8) = *(f32 *)((u8 *)func_006658C0(0) + 0x2E20);
    *(f32 *)(sub + 0xC) = *(f32 *)((u8 *)func_006658C0(1) + 0x2E20);
    p = *(u8 **)(sub + 0x94);
    if (p != 0) {
        *(f32 *)(sub + 0x90) = *(f32 *)(p + 0x2E8);
    }
}
