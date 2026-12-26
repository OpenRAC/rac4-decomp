#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_plugin_manager_reset_plugins(s32);
extern void *web_manager;

/* Passes the word at offset 0x30D0 of the global object to `web_plugin_manager_reset_plugins`. */
void web_manager_reset_plugins(void) {
    web_plugin_manager_reset_plugins(*(s32 *)((u8 *)web_manager + 0x30D0));
}
