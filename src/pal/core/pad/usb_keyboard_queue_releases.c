/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"

/* Queues a release event (action 2) and clears the held bit for each key that was held but is
   not in the new report. Returns 0, or 0x8000000D when the 10-entry queue is full. */
s32 usb_keyboard_queue_releases(u8 *keyboard, u8 *report)
{
    s32 held_count = *(s32 *)(keyboard + 0x100);
    u8 *report_keys = report + 0x14;
    s32 report_count = *(s16 *)(report + 0x10);
    s32 i = 0;
    s32 status = 0;
    if (held_count > 0) {
        s32 one = 1;
        u8 *events = keyboard + 0x28;
        u8 *held_keys = keyboard + 0x104;
        for (; i < *(s32 *)(keyboard + 0x100); i++, held_keys++) {
            u8 key = *held_keys;
            s32 found;
            s32 j = 0;

            if (report_count > 0) {
                do {
                    if (key == report_keys[j]) {
                        found = 1;
                        goto searched;
                    }
                    j++;
                } while (j < report_count);
            }
            found = 0;
        searched:
            if (found) {
                continue;
            }
            {
                u8 *queue = keyboard + 0x24;
                u8 *e;
                s32 slot;
                s32 v;
                s32 event = 2;
                s32 k;
                u8 held_bits;
                u8 mask;
                slot = *(u16 *)(queue + 2);
                k = (key >> 3) + 0xE0;
                held_bits = *(u8 *)(keyboard + k);
                mask = one << (key & 7);
                *(u8 *)(keyboard + k) = held_bits & ~mask;
                if (*(u16 *)(queue + 2) >= 10) {
                    status = 0x8000000D;
                    continue;
                }
                v = *(s32 *)report;
                *(s32 *)(events + (slot << 4)) = v;
                e = queue + (slot << 4);
                status = 0;
                *(s16 *)(e + 8) = key;
                *(s16 *)(e + 0xC) = *(u8 *)(report + 0xA);
                *(s16 *)(e + 0xE) = *(u8 *)(report + 0xB);
                *(s16 *)(e + 0x10) = event;
                *(u16 *)(queue + 2) = *(u16 *)(queue + 2) + 1;
            }
        }
    }
    return status;
}
