/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeDiscoveryProbe DmeDiscoveryProbe;
struct DmeDiscoveryProbe {
    u8 state;
    char _p1[0x3];
    NetAddressWords address;
    char _pC[0x10];
    void (*callback)(s32, u8 *, s32);
};

extern s32 rt_discovery_close(void);
extern s32 dme_map_transport_error(s32);
extern void libc_memset(void *, s32, s32);
extern DmeDiscoveryProbe dme_discovery_probes[];
extern s32 dme_discovery_active[];

/* Fails every outstanding discovery probe with error 14, stops discovery and clears the probe
   table. Returns 0 or the mapped error. */
s32 dme_stop_probes(void)
{
    u8 address[0x10];
    u32 i;

    for (i = 0; i < 0x100; i++) {
        DmeDiscoveryProbe *probe = &dme_discovery_probes[i];
        if (probe->state == 1 || probe->state == 2) {
            probe->state = 4;
        }
        if (probe->state == 4) {
            rt_address_format(address, probe->address);
            if (probe->callback != NULL) {
                probe->callback(0xE, address, 0);
                probe->callback = NULL;
            }
            probe->state = 0;
        }
    }

    if (dme_discovery_active[0] != 0) {
        s32 error = dme_map_transport_error(rt_discovery_close());
        if (error != 0) {
            return error;
        }
        dme_discovery_active[0] = 0;
    }

    libc_memset(dme_discovery_probes, 0, 0x2000);
    return 0;
}
