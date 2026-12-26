/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x30D0];
    s32 plugin_manager;
};

s32 web_plugin_manager_dispatch_event(s32, s32, s32);

/* Passes an event code and value to the object at 0x30D0 of the manager. */
void web_manager_dispatch_event(WebManager *manager, s32 event, s32 value) {
    web_plugin_manager_dispatch_event(manager->plugin_manager, value, event);
}
