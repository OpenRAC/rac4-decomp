#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x68];
    s32 (*list_dns_servers)(void *, s32, s32 *);
} RtSocketApi;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x68. */
s32 rt_list_dns_servers(void *servers, s32 max, s32 *count) {
    return ((RtSocketApi *)rt_socket_api[0])->list_dns_servers(servers, max, count);
}
