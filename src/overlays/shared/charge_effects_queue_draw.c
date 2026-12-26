#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 draw_callbacks;
extern void charge_effects_draw(void);
extern void func_0054A4E8(s32, s32, s32);

s32 charge_effects_list_head = 0;
s32 charge_effects_last_frame = 0;

// Relink the item's +0x38 pointer: on a fresh state value clear it and re-run
// the item-list handler, otherwise point it at the previously seen item.
void charge_effects_queue_draw(void *arg0) {
    s32 state = game_frame_count;
    unsigned char *block = *(unsigned char **)((unsigned char *)arg0 + 0xAC);
    if (state != charge_effects_last_frame) {
        charge_effects_list_head = (s32)arg0;
        charge_effects_last_frame = state;
        *(unsigned char **)(block + 0x38) = 0;
        func_0054A4E8((s32)&draw_callbacks, (s32)charge_effects_draw, 0);
        return;
    }
    *(unsigned char **)(block + 0x38) = (unsigned char *)charge_effects_list_head;
    charge_effects_list_head = (s32)arg0;
}
