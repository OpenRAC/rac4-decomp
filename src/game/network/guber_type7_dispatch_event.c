#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *moby_get_class_table(s32);
extern void guber_type7_handle_control_event(void);

s32 guber_type7_channel = 0;

/* Delivers a guber event: the channel guber handles control events itself, any other passes it
   to its moby's class handler at +0x14. */
void guber_type7_dispatch_event(void *guber, s32 event) {
    void *class_info;

    if (guber == (void *)guber_type7_channel) {
        guber_type7_handle_control_event();
    } else {
        class_info = moby_get_class_table(*(s32 *)((u8 *)guber + 0x18));
        (*(void (**)(s32, s32))((u8 *)class_info + 0x14))(*(s32 *)((u8 *)guber + 0x18), event);
    }
}
