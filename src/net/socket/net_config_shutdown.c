/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_config_ready;
extern s32 net_config_module_id;
extern s32 func_0012C888(s32, s32, s32, s32 *);
extern s32 func_0012CA90(s32);
/* If the configuration module is up, stops and unloads it. Returns the status of those calls, 0
   on success. */
s32 net_config_shutdown(void) {
    s32 status;
    if (net_config_ready != 0) {
        if (func_0012C888(net_config_module_id, 0, 0, &status) >= 0) {
            status = func_0012CA90(net_config_module_id);
            if (status >= 0) {
                net_config_ready = 0;
                status = 0;
            }
        }
    }
    return status;
}
