#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void message_trigger_get_done_value(void);
extern void message_trigger_is_done(void);
void *message_trigger_interface[2] = {(void *)message_trigger_get_done_value, (void *)message_trigger_is_done};

/* For selector 20 writes 8 to *out and returns the table of this object's two query functions; 0
   for any other selector. */
s32 message_trigger_get_interface(s32 unused, s32 selector, u32 *out) {
    if (selector == 20) {
        *out = 8;
        return (u32)message_trigger_interface;
    }
    return 0;
}
