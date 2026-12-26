#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x3C];
    s32 (*resolve_host)();
} RtSocketApi;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x3C. */
s32 rt_resolve_host(void) {
    return ((RtSocketApi *)rt_socket_api[0])->resolve_host();
}
