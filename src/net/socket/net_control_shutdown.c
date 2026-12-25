/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 D_001AD3AC;
extern s32 net_control_module_id;
extern int func_0012C888(s32, s32, s32, s32 *);
extern int func_0012CA90(s32);

/* Stops and unloads the network control module unless bit 1 of flags is set. Returns 0 or the
   failing status. */
int net_control_shutdown(s32 flags)
{
    s32 status = 0;
    if (!(flags & 2)) {
        if (D_001AD3AC != 0) {
            if (func_0012C888(net_control_module_id, 0, 0, &status) >= 0) {
                status = func_0012CA90(net_control_module_id);
                if (status >= 0) {
                    D_001AD3AC = 0;
                    status = 0;
                }
            }
        }
    }
    return status;
}
