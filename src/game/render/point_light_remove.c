#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void mem_clear_quadword_pairs(void *, s32);
extern void point_light_flush_lists();
extern u8 point_lights_short[];
extern u8 point_light_slots_short[];

// Clears two table slots of size 0x20 and 0x30, indexed by arg0 when it is below 8.
void point_light_remove(u32 arg0) {
    if (arg0 < 8U) {
        point_light_flush_lists();
        mem_clear_quadword_pairs((void *)((u8 *)point_lights_short + (arg0 << 5)), 0x20);
        mem_clear_quadword_pairs((void *)((u8 *)point_light_slots_short + arg0 * 0x30), 0x30);
    }
}
