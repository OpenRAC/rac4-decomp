/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void func_00155AE0(s32 a);
extern s32 net_rpc_bind(void *, s32, s32, s32);
extern s32 func_01E9C130(void *a,s32 *p);
extern s32 net_connect_rings(void *a, void *p);
extern s32 func_01EB5C40();
extern s32 rt_read_local_ipv4(void *);
extern s32 rt_read_interface_ipv4(void *);
extern s32 rt_network_started[];
extern s32 D_00169500[];
extern s32 D_00169504[];
extern s32 rt_interface_id[];
extern s32 D_1B26C0[];
extern s32 D_1B2700[];

/* One-time setup: runs the init steps once and sets the done flag. */
s32 func_01EB4E98(void)
{
    s32 r;

    if (rt_network_started[0] != 0) {
        return 0xC351;
    }
    func_00155AE0(0);
    net_rpc_bind(D_1B26C0, 0x800, 0x2000, 0x20);
    if (func_01E9C130(D_1B26C0, D_1B2700) < 0) {
        return 0xC350;
    }
    if (net_connect_rings(D_1B26C0, D_1B2700) != 0) {
        return 0xC350;
    }
    r = func_01EB5C40();
    if (r != 0) {
        return r;
    }
    if (rt_interface_id[0] < 0) {
        return 0xC350;
    }
    r = rt_read_local_ipv4(D_00169500);
    if (r != 0) {
        return r;
    }
    r = rt_read_interface_ipv4(D_00169504);
    if (r == 0) {
        rt_network_started[0] = 1;
    }
    return r;
}
