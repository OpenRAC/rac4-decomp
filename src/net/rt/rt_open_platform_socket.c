/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 ip; s32 f4; } PlatformOpenAddress;

typedef enum { KIND_0, KIND_1, KIND_2, KIND_3 } Kind;
typedef struct {
    Kind f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type2;

typedef struct {
    s64 f0;
    s32 f8;
    s32 socket_type;
    s32 local_port;
    u8 remote_address[0x10];
    s32 remote_port;
    s32 f28[10];
} RtSocketCreateRequest;

typedef struct {
    s32 f0[8];
    s32 local_port;
    s32 f24[10];
} RtSocketInfo;

extern s32 rt_network_started[];
extern u32 rt_random_port_word[];
extern s32 rt_network_rpc_client[];
extern s32 rt_network_rpc_packet[];
extern void *libc_memset(void *, s32, s32);
extern s32 net_queue_socket_create(void *, void *, s32 *, RtSocketCreateRequest *);
extern s32 net_queue_socket_open(void *, void *, s32, s32);
extern s32 net_queue_socket_close(void *, void *, s32, s32);
extern s32 net_socket_control(void *, void *, s32, s32, void *, s32);
extern u32 dme_random_word(void);
extern void rt_socket_address_set_ipv4(u8 *, u32);

static __inline__ s32 random_port(void) {
    u32 *next = &rt_random_port_word[0];
    *next = dme_random_word();
    return *next % 0xEC77 + 5000;
}
/* The time a connection may take: none when the options ask not to wait. */
static __inline__ s32 wait_time(Type2 *options, s32 timeout) {
    return options->f8 == 1 ? 0 : timeout;
}

/* Opens a connection of the kind the options name (0 datagram, 1 listening, 2 outgoing, 3 raw) and starts it. The
   ports of datagram connections are random: five are tried. Sets *ready to whether the caller has to wait, *id to the
   connection and *port, for a listening one, to the port it got. Returns 0 or an error code. */
s32 rt_open_platform_socket(s32 *id, PlatformOpenAddress address, s32 *port, Type2 *options, s32 *ready) {
    RtSocketCreateRequest request;
    RtSocketInfo info;
    s32 connection = 0;
    s32 on;
    s32 n = -1;
    register s32 timeout __asm__("$23") = 10000; /* FAKEMATCH: a pin; global-alloc ranks it one reference behind the address of request, which would get $s7. */
    s32 host = address.ip;
    s32 i;

    *id = 0;
    if (rt_network_started[0] == 0) {
        return 5;
    }
    *ready = 0;
    libc_memset(&request, 0, sizeof(request));
    request.f8 = options->fC;
    if (options->f0 == 0) {
        if (host == 0) {
            return 2;
        }
        if (*port == 0) {
            return 2;
        }
        request.local_port = random_port();
        request.socket_type = 1;
        request.remote_port = *port;
        
        rt_socket_address_set_ipv4(request.remote_address, host);
        timeout = wait_time(options, timeout);
    } else if (options->f0 == 1) {
        if (options->f4 <= 0) {
            return 2;
        }
        if (*port != 0) {
            n = *port;
        }
        request.local_port = n;
        request.f0 = options->f4;
        request.remote_port = 0;
        request.socket_type = 0;
    } else if (options->f0 == 3) {
        request.local_port = 1;
        request.socket_type = 3;
        request.remote_port = 0;
        rt_socket_address_set_ipv4(request.remote_address, host);
    } else if (options->f0 == 2) {
        request.socket_type = 2;
        request.local_port = *port;
        request.remote_port = 0;
        rt_socket_address_set_ipv4(request.remote_address, host);
        timeout = 0;
    } else {
        return 4;
    }
    if (net_queue_socket_create(rt_network_rpc_client, rt_network_rpc_packet, &connection, &request) != 0) {
        if (options->f0 != 0) {
            goto failed;
        }
        i = 0;
        do {
            i++;
            request.local_port = random_port();
            if (net_queue_socket_create(rt_network_rpc_client, rt_network_rpc_packet, &connection, &request) == 0) {
                goto opened;
            }
        } while (i < 5);
        return 0xC350;
    }
opened:
    n = net_queue_socket_open(rt_network_rpc_client, rt_network_rpc_packet, connection, timeout);
    if (n != 0 && (n != -500 || options->f0 != 2)) {
        net_queue_socket_close(rt_network_rpc_client, rt_network_rpc_packet, connection, 500);
failed:
        return 0xC350;
    }
    if (options->f0 == 0 || options->f0 == 2) {
        on = 1;
        if (net_socket_control(rt_network_rpc_client, rt_network_rpc_packet, connection, 3, &on, sizeof(on)) != 0) {
            return 0xC350;
        }
    }
    if (options->f0 == 1 && *port == 0) {
        libc_memset(&info, 0, sizeof(info));
        if (net_socket_control(rt_network_rpc_client, rt_network_rpc_packet, connection, 1, &info, sizeof(info)) < 0) {
            return 0xC350;
        }
        *port = info.local_port;
    }
    if (options->f0 == 0 && options->f8 == 1) {
        *ready = 0;
    } else {
        *ready = 1;
    }
    *id = connection;
    return 0;
}
