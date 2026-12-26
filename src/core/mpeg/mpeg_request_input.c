/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

int mpeg_request_input(int x);
typedef struct {
    u8 pad0[0x18];
    s32 (*fn)(int, s32 *, s32);
    s32 pad1C;
    s32 gp;
} MpegInputCallback;

/* mpeg_request_input: Issue event 1 to request more stream data from handle's input callback.
 * Return 1 even when no callback is installed. */
int mpeg_request_input(int handle) {
    s32 event[8];
    event[0] = 1;
    if (handle != 0) {
        MpegInputCallback *table = *(MpegInputCallback **)(handle + 0x40);
        if (table != 0) {
            s32 (*callback)(int, s32 *, s32) = table->fn;
            if (callback != 0) {
                void *savedGp;
                savedGp = CpuSwapGp((void *)table->gp);
                callback(handle, event, *(s32 *)((u8 *)table + event[0] * 12 + 0x10));
                CpuSwapGp(savedGp);
            }
        }
    }
    return 1;
}
