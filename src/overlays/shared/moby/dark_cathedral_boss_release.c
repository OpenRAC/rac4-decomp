/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005DD4A0(void *);
s32 moby_set_state_level(void *, s32, s32);
s32 func_005ADC30(s32, s32, s32);
void encounter_refund_reinforcement(void *);
s32 spawn_link_clear(void *);
s32 moby_unit_disable(void *);

// Resets the object and releases the pointer held at data +0x530.
void dark_cathedral_boss_release(void *object)
{
    void *data = *(void **)((u8 *)object + 0xAC);

    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    func_L00_005DD4A0(*(void **)((u8 *)data + 0x530));
    *(void **)((u8 *)data + 0x530) = NULL;
    func_005ADC30(0, 1024, 0);
    moby_set_state_level(object, 18, 2);
    func_L00_005DD4A0(object);
}
