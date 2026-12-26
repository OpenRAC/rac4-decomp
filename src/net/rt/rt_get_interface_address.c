#include "common.h"

#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x38];
    s32 (*get_interface_address)(void *);
} RtSocketApi;

extern s32 rt_socket_api_view[];

/* Returns the global net object's callback stored at offset 0x38. */
s32 rt_get_interface_address(void *address) {
    return ((RtSocketApi *)rt_socket_api_view[0])->get_interface_address(address);
}
