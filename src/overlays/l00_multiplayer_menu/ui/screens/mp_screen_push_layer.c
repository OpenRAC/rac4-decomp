#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_0069EBA8(s32, s32, s32, s32);
extern s32 func_L00_0069DD58(s32, s32);
extern s32 mp_screen_stack_layer_ids[];
s32 D_00220D6C = 0;

// Calls func_L00_0069EBA8 on the fields at 0x23C/0x240, pushes the `mp_screen_stack_layer_ids` entry at the counter, and steps the counter up.
void mp_screen_push_layer(u8 *arg0) {
    func_L00_0069EBA8(*(s32 *)(arg0 + 0x23C), 1, 0, *(s32 *)(arg0 + 0x240));
    func_L00_0069DD58(mp_screen_stack_layer_ids[D_00220D6C], *(s32 *)(arg0 + 0x240));
    D_00220D6C++;
}
