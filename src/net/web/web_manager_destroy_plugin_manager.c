#include "net_allocator.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_manager;
extern s32 web_get_heap();

// When the field at +0x30D0 of the object in `web_manager` is set, pass it to `heap_free` with a value from `web_get_heap`, then clear it.
void web_manager_destroy_plugin_manager(void) {
    s32 v = web_manager;
    v = *(s32 *)(v + 0x30D0);
    if (v != 0) {
        heap_free(web_get_heap(), *(s32 *)(web_manager + 0x30D0));
        v = web_manager;
        *(s32 *)(v + 0x30D0) = 0;
    }
}
