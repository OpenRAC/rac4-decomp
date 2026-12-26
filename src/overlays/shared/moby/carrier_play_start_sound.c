#include "common.h"
#include "names/levels.h"
void func_L00_0066D220(s32, s32, s32);
/* When the word at pvars +0x180 is 0 or 3, sets it to 1 and, if the entry at +0x174 has a
   non-negative value at +0x44, passes that value with the moby at +0x170 to func_L00_0066D220
   (probably plays a sound). */
void carrier_play_start_sound(s32 a0, u8 *pvars) {
    s32 play_state = *(s32 *)(pvars + 0x180);
    u8 *entry;
    s32 value;
    if (play_state != 0 && play_state != 3) return;
    *(s32 *)(pvars + 0x180) = 1;
    entry = *(u8 **)(pvars + 0x174);
    value = *(s32 *)(entry + 0x44);
    if (value < 0) return;
    func_L00_0066D220(value, 0, *(s32 *)(pvars + 0x170));
}
