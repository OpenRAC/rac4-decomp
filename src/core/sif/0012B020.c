/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct FileEventCallback {
    void (*callback)(void *);
    void *argument;
} FileEventCallback;
extern void *D_001A9300;

/* file_event_callback: Invoke the callback and argument in event with the saved global
 * pointer, then enable interrupts. The packet itself is unused. */
void func_0012B020(void *unusedPacket, FileEventCallback *event) {
    void (*callback)(void *) = event->callback;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&D_001A9300);
        callback(event->argument);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
