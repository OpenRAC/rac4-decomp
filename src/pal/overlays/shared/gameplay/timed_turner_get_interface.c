/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 timed_turner_interface[40];
extern u8 timed_turner_progress_interface[8];
extern u8 timed_turner_activation_interface[12];

/* Return the selected dispatch table and its byte size. */
void *timed_turner_get_interface(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0xC:
        *size = sizeof(timed_turner_interface);
        return timed_turner_interface;
    case 0x14:
        *size = sizeof(timed_turner_progress_interface);
        return timed_turner_progress_interface;
    case 0x13:
        *size = sizeof(timed_turner_activation_interface);
        return timed_turner_activation_interface;
    default:
        return NULL;
    }
}
