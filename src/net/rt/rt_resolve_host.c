#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x3C];
    s32 (*resolve_host)(s32, s32);
} RtSocketApi;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x3C. */
s32 rt_resolve_host(s32 name, s32 id) {
    return ((RtSocketApi *)rt_socket_api[0])->resolve_host(name, id);
}
