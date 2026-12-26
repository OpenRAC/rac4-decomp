/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct PadEventPacket {
    u8 pad0[0xC];
    s32 event;
} PadEventPacket;
extern s32 pad_event_callback;
extern void *pad_event_callback_gp;

/* pad_dispatch_event: Call the registered controller callback with the event word from
 * packet. Restore its saved global pointer for the call and reenable interrupts on exit. */
void pad_dispatch_event(PadEventPacket *packet) {
    void (*callback)(s32) = (void (*)(s32))pad_event_callback;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&pad_event_callback_gp);
        callback(packet->event);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
