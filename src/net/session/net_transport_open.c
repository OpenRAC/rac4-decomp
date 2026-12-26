/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { u32 b[2]; } T8;
typedef struct { void *f0; s32 f4; s32 f8; s32 fC; } Req;
typedef struct { s32 socket; char _p4[0x54]; s32 f58; s32 receive_buffer; char _p60[0x2C]; A8 interface_address; NetAddressWords local_address; s32 local_port; } NetTransport;
extern s32 rt_socket_startup(void);
extern void rt_address_clear(T8 *);
extern void dme_heap_calloc(s32 *, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 rt_socket_create(NetTransport *, T8, s32, Req *);
extern s32 rt_socket_port(s32, s32 *);
extern s32 rt_get_interface_address(A8 *);
/* Opens the transport: allocates two 0x5AA-byte buffers, opens a socket, then reads back its
   port and the local addresses. Returns 0 or an error code, 100 when out of memory. */
s32 net_transport_open(NetTransport *transport) {
    Req options;
    T8 any_address;
    s32 result = rt_socket_startup();
    if (result != 0) {
        return result;
    }
    rt_address_clear(&any_address);
    dme_heap_calloc(&transport->f58, 0x5AA);
    if (transport->f58 == 0) {
        return 100;
    }
    dme_heap_calloc(&transport->receive_buffer, 0x5AA);
    if (transport->receive_buffer == 0) {
        return 100;
    }
    libc_memset(&options, 0, sizeof(options));
    options.f4 = 0x5AA;
    options.f0 = (void *)1;
    result = rt_socket_create(transport, any_address, transport->local_port, &options);
    if (result != 0) {
        return result;
    }
    result = rt_socket_port(transport->socket, &transport->local_port);
    if (result != 0) {
        return result;
    }
    result = rt_get_local_address(&transport->local_address.f0);
    if (result != 0) {
        return result;
    }
    return rt_get_interface_address(&transport->interface_address);
}
