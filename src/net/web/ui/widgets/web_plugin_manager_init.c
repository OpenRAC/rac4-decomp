/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 web_plugin_manager_clear_lists();

/* Empty function. */
void web_plugin_manager_init(void) {
    web_plugin_manager_clear_lists();
}
