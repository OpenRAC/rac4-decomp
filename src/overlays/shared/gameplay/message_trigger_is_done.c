#include "common.h"
#include "names/levels.h"

extern s32 message_trigger_any_slot_active(const u8 *object);

/* Returns 1 when the trigger has played at least once and either does not need its slots idle or
   none of them is active. */
s32 message_trigger_is_done(const u8 *object)
{
    const u8 *state = *(const u8 *const *)(object + 0xAC);
    s32 result = 0;
    if (state[0x96] != 0) {
        if (state[0x95] == 0 || message_trigger_any_slot_active(object) == 0)
            result = 1;
    }
    return result;
}
