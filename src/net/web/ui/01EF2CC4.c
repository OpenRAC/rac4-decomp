/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 func_01EF2C94(s32);
s32 func_01EF2DB8(s32);
extern s32 ui_factory_registry[];

/* Returns the widget factory registry, allocating and constructing it on first use. */
s32 func_01EF2CC4(void) {
    s32 registry;

    if (ui_factory_registry[0] == 0) {
        registry = func_01EF2DB8(0x204);
        func_01EF2C94(registry);
        ui_factory_registry[0] = registry;
    }
    return ui_factory_registry[0];
}
