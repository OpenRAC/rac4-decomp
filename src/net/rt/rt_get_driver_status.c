#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x44];
    s32 (*get_driver_status)();
} RtSocketApi;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x44. */
s32 rt_get_driver_status(void) {
    return ((RtSocketApi *)rt_socket_api[0])->get_driver_status();
}
