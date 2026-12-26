/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void drone_reset(void *);
extern s32 moby_start_action(s32 object, s32 mode, void (*callback)(s32, s32),
                        s32 force, s32 freeze, s32 reset, f32 speed);
extern void moby_set_state(void *, u8, s32);

/* Raise the object and change its animation when it enters state 3. */
void drone_handle_command(u8 *object, s32 state)
{
    drone_reset(object);
    if (state == 3) {
        vu0_q position = *(vu0_q *)(object + 0x10);
        vu0_q height;

        __asm__("qmtc2 %1, %0" : "=j"(height) : "r"(0x40000000)); /* 2.0f */
        __asm__("vaddx.z %0, %0, %1x" : "+j"(position) : "j"(height));
        *(vu0_q *)(object + 0x10) = position;
        moby_start_action((s32)object, 6, NULL, 1, 0, 1, 0.0f);
        moby_set_state(object, 12, 4);
    }
}


