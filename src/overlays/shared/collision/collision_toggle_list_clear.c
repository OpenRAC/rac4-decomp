#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 func_00534218(void *, s32, s32);
extern s32 collision_toggle_mobys[];
#define D_00172638 (D_0038D700[0])

/* Clears the 64-entry moby list used to toggle collision. */
void collision_toggle_list_clear(void) {
    func_00534218(&net_game_report_data, 0, 0x100);
}
