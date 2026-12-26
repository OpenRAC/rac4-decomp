#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern s32 message_trigger_all_entries_clear(u8 *owner);
extern void message_trigger_reset_used(u8 *owner);
extern s32 message_trigger_count_unused(u8 *owner);
extern void message_trigger_take_nth_unused(u8 *owner, s32 value, s32 flag, s32 a, s32 b);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 D_00171DE0_[];

// Dispatch on the mode byte at +0x92 of the linked +0xAC object and forward to `message_trigger_take_nth_unused`.
void message_trigger_pick_message(u8 *owner, s32 out_message, s32 out_id) {
    s32 value;
    switch (*(*(u8 **)(owner + 0xAC) + 0x92)) {
    case 0:
        message_trigger_take_nth_unused(owner, func_L00_005E60D0(0, message_trigger_count_unused(owner) - 1), 0, out_message, out_id);
        break;
    case 1:
        message_trigger_take_nth_unused(owner, 0, 1, out_message, out_id);
        break;
    case 3:
        if (message_trigger_all_entries_clear(owner) != 0) {
            message_trigger_reset_used(owner);
            message_trigger_take_nth_unused(owner, func_L00_005E60D0(0, message_trigger_count_unused(owner) - 1), 0, out_message, out_id);
            break;
        }
    case 2:
        message_trigger_take_nth_unused(owner, func_L00_005E60D0(0, message_trigger_count_unused(owner) - 1), 1, out_message, out_id);
        break;
    case 4:
        value = 0;
        if (multiplayer_match_mode == 0) value = coop_campaign_active == 1;
        message_trigger_take_nth_unused(owner, value, 0, out_message, out_id);
        break;
    case 5:
        message_trigger_take_nth_unused(owner, D_00171DE0_[0] == 0, 0, out_message, out_id);
        break;
    }
}
