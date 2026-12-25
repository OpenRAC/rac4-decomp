#include "common.h"
#include "names/levels.h"

extern s32 D_003F3D58[];
extern void mp_message_queue_remove(s32, s32);

s8 D_00220A5C = 0;

/* Clears a flag byte and calls `mp_message_queue_remove` with a global value and -1 */
void func_L00_0070A808(void) {
    mp_message_queue_remove(D_003F3D58[0], -1);
    D_00220A5C = 0;
}
