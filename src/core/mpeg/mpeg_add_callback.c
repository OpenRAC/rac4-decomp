/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    void *function;
    void *argument;
    void *gp;
} Handler;

typedef struct {
    u8 pad00[0xC];
    Handler handlers[1];
} Table;

typedef struct {
    u8 pad00[0x40];
    Table *table;
} Device;

/* Installs a handler with its argument and this program's $gp. Returns the handler that was there. */
void *mpeg_add_callback(Device *device, s32 number, void *function, void *argument) {
    Table *table = device->table;
    void *old = table->handlers[number].function;

    table->handlers[number].function = function;
    table->handlers[number].argument = argument;
    table->handlers[number].gp = CpuGetGp();
    return old;
}
