/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 web_manager_shutdown(s32);
s32 web_sockets_cleanup(s32);
extern s32 web_manager;

/* If the web manager exists, shuts `manager` down and frees it when `free_memory` is set. */
void web_manager_destroy(s32 manager, s32 free_memory) {
    if (web_manager != 0) {
        web_manager_shutdown(manager);
        if (free_memory != 0) {
            web_sockets_cleanup(manager);
        }
    }
}
