/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    s32 (*fn)();
    s32 arg;
    void *gp;
} MpegHandler;
typedef struct {
    u8 pad[0xC];
    MpegHandler entries[1];
} MpegCallbacks;
typedef struct {
    u8 pad[0x40];
    MpegCallbacks *callbacks;
} MpegCallbackHandle;

/* mpeg_dispatch_callback: Select a callback on handle by the first word of event and restore
 * its global pointer for the call. Return its result or zero if absent. */
s32 mpeg_dispatch_callback(s32 handle, s32 *event)
{
    MpegCallbackHandle *owner = (MpegCallbackHandle *)handle;
    MpegCallbacks *table;
    void *savedGp;
    s32 (*callback)();
    s32 result = 0;

    if (owner != 0) {
        table = owner->callbacks;
        if (table != 0) {
            callback = table->entries[*event].fn;
            if (callback != 0) {
                savedGp = CpuSwapGp(table->entries[*event].gp);
                result = callback(handle, event, table->entries[*event].arg);
                CpuSwapGp(savedGp);
            }
        }
    }
    return result;
}
