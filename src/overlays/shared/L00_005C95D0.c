#include "common.h"
#include "names/level_00.h"

extern u8 message_playback_state_l00[];
extern u8 D_00171D3D[];
extern s32 *message_table;
extern void func_0061E508(s32, s32);

// Run the indexed action when the global state allows it.
void func_L00_005C95D0(void) {
    if (message_playback_state_l00[0x26] != 0) {
        if (*(s32 *)message_playback_state_l00 == 1) {
            if (*D_00171D3D != 0) {
                s32 index = *(s32 *)(message_playback_state_l00 + 0x10);
                if (index != -1) {
                    func_0061E508(message_table[index * 4], 2);
                }
            }
        }
    }
}
