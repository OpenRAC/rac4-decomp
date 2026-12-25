#include "common.h"
#include "names/game.h"

extern void copy_aligned();

/* Appends size bytes of data to a network event's payload and grows the size field in its header
   to match. */
void guber_event_write(u8 *event, s32 data, s32 size) {
    s32 used;
    s32 used_bytes;
    s32 header;

    copy_aligned(event + (event[0x54] + 0xC));
    event[0x54] = event[0x54] + size;
    used = event[0x54];
    header = *(s32 *)event;
    used_bytes = used & 0xFF;
    if ((((u32)header >> 4) & 0x3F) < used_bytes) {
        *(s32 *)event = (header & -0x3F1) | ((used_bytes & 0x3F) << 4);
    }
}
