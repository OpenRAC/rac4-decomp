/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct PadEventPacket {
    u8 pad0[0xC];
    s32 event;
} PadEventPacket;
extern s32 D_00167C20;
extern void *D_001AF280;

/* pad_dispatch_event: Call the registered controller callback with the event word from
 * packet. Restore its saved global pointer for the call and reenable interrupts on exit. */
void func_0013B320(PadEventPacket *packet) {
    void (*callback)(s32) = (void (*)(s32))D_00167C20;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&D_001AF280);
        callback(packet->event);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
