#include "common.h"
#include "names/levels.h"

extern s32 trigger_relay_init(void);
extern s32 trigger_relay_is_satisfied(void *);
extern void trigger_relay_activate_targets(void *);
extern void trigger_relay_reset(void *);
extern void moby_set_state_level(void *, s32, s32);

// Run the validation and choose whether to reset or start the follow-up action.
void trigger_relay_update(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);

    if (trigger_relay_init() != 0) return;
    if (*(u8 *)((u8 *)object + 0x20) == 2) return;
    if (trigger_relay_is_satisfied(object) == 0) return;
    trigger_relay_activate_targets(object);
    if (*(s32 *)(linked + 0x44) == 0) {
        moby_set_state_level(object, 2, -1);
        return;
    }
    trigger_relay_reset(object);
}
