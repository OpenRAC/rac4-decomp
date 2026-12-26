/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 net_control_initialized_pal;
extern s32 net_control_module_id;
extern int lf_stop_module(s32, s32, s32, s32 *);
extern int lf_unload_module(s32);

/* Stops and unloads the network control module unless bit 1 of flags is set. Returns 0 or the
   failing status. */
int func_01E9A590__pal(s32 flags)
{
    s32 status = 0;
    if (!(flags & 2)) {
        if (net_control_initialized_pal != 0) {
            if (lf_stop_module(net_control_module_id, 0, 0, &status) >= 0) {
                status = lf_unload_module(net_control_module_id);
                if (status >= 0) {
                    net_control_initialized_pal = 0;
                    status = 0;
                }
            }
        }
    }
    return status;
}
