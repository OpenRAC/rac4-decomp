/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct FileEventCallback {
    void (*callback)(void *);
    void *argument;
} FileEventCallback;
extern void *file_callback_global_pointer;

/* file_event_callback: Invoke the callback and argument in event with the saved global
 * pointer, then enable interrupts. The packet itself is unused. */
void file_event_callback(void *unusedPacket, FileEventCallback *event) {
    void (*callback)(void *) = event->callback;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&file_callback_global_pointer);
        callback(event->argument);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
