#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 charge_effects_list_head = 0;
extern void ground_sheets_draw_spreading(void *);
extern void ground_sheets_beam_update(void *);
extern void ground_sheets_draw_colored(void *);
extern void func_0047D6A8(void *);
extern void hero_update_anim_layers(s32);

// Walk the list from `charge_effects_list_head` (next item through the +0xAC block's +0x38
// pointer) and run the handler for each item's state byte at +0x20: states 1
// and 2 share one, states 3-6 have one each.
void charge_effects_draw(void) {
    u8 *item = (u8 *)charge_effects_list_head;
    s32 type;
    while (item != 0) {
        type = *(u8 *)(item + 0x20);
        switch (type) {
        case 1: case 2: ground_sheets_draw_spreading(item); break;
        case 3: ground_sheets_beam_update(item); break;
        case 4: hero_update_anim_layers((s32)item); break;
        case 5: func_0047D6A8(item); break;
        case 6: ground_sheets_draw_colored(item); break;
        default: break;
        }
        item = *(u8 **)(*(u8 **)(item + 0xAC) + 0x38);
    }
}
