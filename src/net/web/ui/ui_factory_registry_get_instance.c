/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 ui_factory_registry_init(s32);
s32 ui_factory_registry_alloc(s32);
extern s32 ui_factory_registry[];

/* Returns the widget factory registry, allocating and constructing it on first use. */
s32 ui_factory_registry_get_instance(void) {
    s32 registry;

    if (ui_factory_registry[0] == 0) {
        registry = ui_factory_registry_alloc(0x204);
        ui_factory_registry_init(registry);
        ui_factory_registry[0] = registry;
    }
    return ui_factory_registry[0];
}
