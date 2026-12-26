#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
typedef int u128 __attribute__((mode(TI)));

/* Copy the object's 16-byte state block in, resetting its timer when its call state is not 2. */
void control_boss_send_moby_to_point(void *arg0, void *arg1) {
    u8 *linked = *(u8 **)((u8 *)arg0 + 0xAC);
    if (*(u8 *)((u8 *)arg0 + 0x20) != 2) {
        moby_set_state_level((u8 *)arg0, 2, -1);
        *(f32 *)(linked + 0x50) = 0.016666668f;
    }
    *(u128 *)(linked + 0x10) = *(u128 *)arg1;
}
