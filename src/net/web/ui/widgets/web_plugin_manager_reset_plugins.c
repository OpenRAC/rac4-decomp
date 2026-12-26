/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 plugins[10]; s32 plugin_count; } PluginRegistry;
void web_plugin_clear_slots(s32);
/* Calls `web_plugin_clear_slots` on each of the registry objects (count at +0x28). */
void web_plugin_manager_reset_plugins(PluginRegistry *registry) {
    s32 i;
    for (i = 0; i < registry->plugin_count; i++) {
        web_plugin_clear_slots(registry->plugins[i]);
    }
}
