/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "net_configured_address.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { NetAddressWords f0 __attribute__((packed)); s32 f8; } Type3;
struct NetAddressCompletionContext { char pad[0x400]; Type3 *f400; };
typedef struct { s32 kind; u8 f4[16]; s32 port; } DmeEndpoint;
typedef struct { s32 completed; s32 f4; DmeEndpoint endpoints[2]; } DmeEndpointReport;

extern DmeEndpointReport dme_resolved_endpoints[];
extern void (*dme_address_callback)(DmeEndpointReport *);

/* Records the completion and reports the two configured addresses. */
void func_01EA5278__pal(NetAddressSession *session, s32 error, NetAddressWords address, s32 port, NetAddressCompletionContext *context) {
    DmeEndpoint *endpoint;
    NetConfiguredAddress *configured;
    u32 i;

    if (error == 0) {
        dme_address_records.entries[0].fC = port;
        dme_address_records.entries[0].f4.words = address;
        if (context != 0 && context->f400 != 0) {
            context->f400->f0 = address;
            context->f400->f8 = port;
        }
    }
    dme_resolved_endpoints[0].f4 = error ? 0x25 : 0;
    dme_resolved_endpoints[0].completed = 1;
    endpoint = dme_resolved_endpoints[0].endpoints;
    configured = dme_address_records.entries;
    for (i = 0; i < 2; i++) {
        endpoint->kind = configured->f0;
        endpoint->port = configured->fC;
        rt_address_format(endpoint->f4, configured->f4.words);
        configured++;
        endpoint++;
    }
    dme_address_callback(&dme_resolved_endpoints[0]);
}
