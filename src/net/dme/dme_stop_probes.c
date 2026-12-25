/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type2 Type2;
struct Type2 {
    u8 f0;
    char _p1[0x3];
    NetAddressWords f4;
    char _pC[0x10];
    void (*f1C)(s32, u8 *, s32);
};

extern s32 func_01EA8D80(void);
extern s32 dme_map_transport_error(s32);
extern void libc_memset(void *, s32, s32);
extern Type2 dme_discovery_probes[];
extern s32 dme_discovery_active[];

/* Fails every outstanding discovery probe with error 14, stops discovery and clears the probe
   table. Returns 0 or the mapped error. */
s32 dme_stop_probes(void)
{
    u8 address[0x10];
    u32 i;

    for (i = 0; i < 0x100; i++) {
        Type2 *probe = &dme_discovery_probes[i];
        if (probe->f0 == 1 || probe->f0 == 2) {
            probe->f0 = 4;
        }
        if (probe->f0 == 4) {
            func_01EA8C38(address, probe->f4);
            if (probe->f1C != NULL) {
                probe->f1C(0xE, address, 0);
                probe->f1C = NULL;
            }
            probe->f0 = 0;
        }
    }

    if (dme_discovery_active[0] != 0) {
        s32 error = dme_map_transport_error(func_01EA8D80());
        if (error != 0) {
            return error;
        }
        dme_discovery_active[0] = 0;
    }

    libc_memset(dme_discovery_probes, 0, 0x2000);
    return 0;
}
