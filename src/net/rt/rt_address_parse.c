#include "net_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x64];
    s32 (*address_parse)(void *, const void *);
} RtSocketApi;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x64. */
s32 rt_address_parse(void *out, const void *address) {
    return ((RtSocketApi *)rt_socket_api[0])->address_parse(out, address);
}
