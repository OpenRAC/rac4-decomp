/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { NetAddressWords f0 __attribute__((packed)); s32 f8; } Type3;
struct NetAddressCompletionContext { char pad[0x400]; Type3 *f400; };
typedef struct { s32 f0; u8 f4[16]; s32 f14; } Type5;
typedef struct { s32 f0; s32 f4; Type5 f8[2]; } Type6;

extern Type6 dme_resolved_endpoints[];
extern void (*dme_address_callback)(Type6 *);

/* Records the completion and reports the two configured addresses. */
void dme_on_address_resolved(NetAddressSession *session, s32 error, NetAddressWords address, s32 port, NetAddressCompletionContext *context) {
    Type5 *endpoint;
    NetConfiguredAddress *configured;
    u32 i;

    if (error == 0) {
        D_001AF8F8.entries[0].fC = port;
        D_001AF8F8.entries[0].f4.words = address;
        if (context != 0 && context->f400 != 0) {
            context->f400->f0 = address;
            context->f400->f8 = port;
        }
    }
    dme_resolved_endpoints[0].f4 = error ? 0x25 : 0;
    dme_resolved_endpoints[0].f0 = 1;
    endpoint = dme_resolved_endpoints[0].f8;
    configured = D_001AF8F8.entries;
    for (i = 0; i < 2; i++) {
        endpoint->f0 = configured->f0;
        endpoint->f14 = configured->fC;
        func_01EA8C38(endpoint->f4, configured->f4.words);
        configured++;
        endpoint++;
    }
    dme_address_callback(&dme_resolved_endpoints[0]);
}
