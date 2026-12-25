/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { u32 b[2]; } T8;
typedef struct { void *f0; s32 f4; s32 f8; s32 fC; } Req;
typedef struct { s32 f0; char _p4[0x54]; s32 f58; s32 f5C; char _p60[0x2C]; A8 f8C; NetAddressWords f94; s32 f9C; } Conn;
extern s32 func_01EA7408(void);
extern void func_01EA8B78(T8 *);
extern void dme_heap_calloc(s32 *, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 rt_socket_create(Conn *, T8, s32, Req *);
extern s32 rt_socket_port(s32, s32 *);
extern s32 func_01EA7D70(A8 *);
/* Opens the transport: allocates two 0x5AA-byte buffers, opens a socket, then reads back its
   port and the local addresses. Returns 0 or an error code, 100 when out of memory. */
s32 func_01EC20E8(Conn *transport) {
    Req options;
    T8 any_address;
    s32 result = func_01EA7408();
    if (result != 0) {
        return result;
    }
    func_01EA8B78(&any_address);
    dme_heap_calloc(&transport->f58, 0x5AA);
    if (transport->f58 == 0) {
        return 100;
    }
    dme_heap_calloc(&transport->f5C, 0x5AA);
    if (transport->f5C == 0) {
        return 100;
    }
    libc_memset(&options, 0, sizeof(options));
    options.f4 = 0x5AA;
    options.f0 = (void *)1;
    result = rt_socket_create(transport, any_address, transport->f9C, &options);
    if (result != 0) {
        return result;
    }
    result = rt_socket_port(transport->f0, &transport->f9C);
    if (result != 0) {
        return result;
    }
    result = func_01EA7D48(&transport->f94.f0);
    if (result != 0) {
        return result;
    }
    return func_01EA7D70(&transport->f8C);
}
