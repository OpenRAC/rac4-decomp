/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct NetContext {
    char _p0[0x10];
    s32 resolver_error;
    char f14[0x40];
    s32 f54;
} NetContext;

typedef struct HostEntry {
    char *f0;
    char **f4;
    s32 address_type;
    s32 address_length;
    char **address_list;
} HostEntry;

s32 net_rpc_resolve(void *, s32, s32, void *, s32, s32, s32);
s32 net_lock(void);
void net_unlock_mp(void);
void *net_context_get_mp(s32);
s32 net_return_mp(void *, s32);
void net_ip_from_sockaddr_mp(void *, void *);
s32 net_error_to_errno(s32);
extern char resolver_address[];
extern HostEntry resolver_host_entry[];
extern char *D_004A9BB8[];
extern char *resolver_host_address_list[];

/* Resolves a host name over the network module and returns a static host entry holding the one
   address, or 0 with a resolver error code in the context. */
HostEntry *gethostbyname_mp(s32 host_name) {
    char buf[16];
    NetContext *context;
    s32 result;
    HostEntry *entry = resolver_host_entry;

    context = net_context_get_mp(0);
    if (context != 0) {
        context->resolver_error = 0;
        net_unlock_mp();
        result = net_rpc_resolve(context->f14, context->f54, 0x41, buf, host_name, 0, 0);
        if (net_lock() < 0) {
            context->resolver_error = -1;
            net_return_mp(context, -1);
        } else if (result < 0) {
            if (result == -500 || result == -515) {
                context->resolver_error = 1;
                net_return_mp(context, 0);
            } else if (result == -516) {
                context->resolver_error = 2;
                net_return_mp(context, 0);
            } else if (result == -517) {
                context->resolver_error = 3;
                net_return_mp(context, 0);
            } else if (result == -518) {
                context->resolver_error = 4;
                net_return_mp(context, 0);
            } else {
                context->resolver_error = -1;
                net_return_mp(context, net_error_to_errno(result));
            }
        } else {
            entry->f0 = 0;
            entry->f4 = D_004A9BB8;
            entry->address_type = 2;
            entry->address_length = 4;
            net_ip_from_sockaddr_mp(resolver_address, buf);
            context->resolver_error = 0;
            resolver_host_address_list[0] = resolver_address;
            entry->address_list = resolver_host_address_list;
            net_return_mp(context, 0);
            return entry;
        }
    }
    return 0;
}
