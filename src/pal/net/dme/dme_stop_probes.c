/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

/* Moves entries in state 1 or 2 to state 4, notifies and clears every state-4 entry, then releases the held handle and clears the table. */
s32 dme_stop_probes(void) {
    u8 address[16];
    DmeDiscoveryProbe *p;
    u32 i;
    s32 ret;

    p = dme_discovery_probes;
    for (i = 0; i < 0x100; i++, p++) {
        if ((u8)(p->state - 1) < 2) {
            p->state = 4;
        }
        if (p->state == 4) {
            rt_address_format(address, p->address);
            if (p->callback != NULL) {
                p->callback(0xE, address, 0);
                p->callback = NULL;
            }
            p->state = 0;
        }
    }
    if (dme_discovery_active[0] != 0) {
        ret = dme_map_transport_error(rt_discovery_close());
        if (ret != 0) {
            return ret;
        }
        dme_discovery_active[0] = 0;
    }
    libc_memset(dme_discovery_probes, 0, 0x2000);
    return 0;
}
