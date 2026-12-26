#include "battledome_effect_slot.h"
#include "names/level_41.h"
#include "names/levels.h"

/* Clear one slot in the effect table. */
void command_menu_flash_clear(s32 arg0) {
    command_menu_flash_slots[arg0].flag = 0;
    command_menu_flash_slots[arg0].at4.bits = 0;
    command_menu_flash_slots[arg0].at8.bits = 0;
}
