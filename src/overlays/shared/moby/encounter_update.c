#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

u8 D_0021E921 = 0;
extern s32 game_frame_count;
extern s32 game_state;
extern s32 moby_array;
extern s32 func_L00_005A00F8(void);
extern void squad_remove_finished_members(void *arg0);
extern void squad_draw_cell_sparks(void *arg0);
extern void squad_update_target_list(void *arg0);
extern void squad_update_path_maps(u8 *arg0);
extern void squad_update_tasks(void *arg0);
extern void squad_cluster_members(void *arg0);
extern void encounter_reset(void *arg0);
extern s32 encounter_is_finished(u8 *owner);
extern void squad_store_mobys(void *arg0);
extern void squad_restore_stored_mobys(u8 *arg0);
extern void encounter_update_reinforcements(void *arg0);
extern void encounter_update_waves(void *arg0);
extern void moby_set_switch(void *, s16);

// Step an object's state machine (+0x3E1) and report whether it is finished or idle.
s32 encounter_update(u8 *obj) {
    s32 result;

    if (D_0021E921 == 0) {
        return 1;
    }
    switch (obj[0x3E1]) {
    case 0:
        encounter_reset(obj);
        obj[0x3E1] = 1;
        break;
    case 1:
        if (obj[0x404] != 0) {
            if (game_frame_count < 5) {
                return 1;
            }
            if (func_L00_005A00F8() != 0) {
                return 1;
            }
            if (game_state == 2) {
                return 1;
            }
        }
        squad_remove_finished_members(obj);
        encounter_update_waves(obj);
        squad_cluster_members(obj);
        squad_update_path_maps(obj);
        squad_update_tasks(obj);
        encounter_update_reinforcements(obj);
        squad_update_target_list(obj);
        squad_store_mobys(obj);
        squad_draw_cell_sparks(obj);
        if (encounter_is_finished(obj) != 0) {
            obj[0x3E1] = 3;
        }
        break;
    case 2:
        squad_restore_stored_mobys(obj);
        break;
    case 3:
        if (*(s32 *)(obj + 0x3FC) != -1 && obj[0x405] == 0) {
            obj[0x405] = 1;
            moby_set_switch((void *)(moby_array + (*(s32 *)(obj + 0x3FC) << 8)), -1);
        }
        break;
    }
    result = 0;
    if (encounter_is_finished(obj) == 0 || obj[0x3E1] != 3 ||
        (*(s32 *)(obj + 0x3FC) != -1 && obj[0x405] == 0)) {
        result = 1;
    }
    return result;
}
