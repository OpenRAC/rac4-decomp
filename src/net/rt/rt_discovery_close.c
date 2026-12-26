/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void rt_socket_close(void *arg0);
extern s32 rt_address_discovery_short[];

// Release the held handle if one is active: 0 on success, 5 if none.
s32 rt_discovery_close(void) {
    s32 *p = rt_address_discovery_short;
    if (p[0] != 0) {
        rt_socket_close((void *)p[1]);
        p[0] = 0;
        return 0;
    }
    return 5;
}
