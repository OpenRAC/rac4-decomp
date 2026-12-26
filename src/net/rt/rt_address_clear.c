#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x50];
    void (*address_clear)(s32);
} RtSocketApi;

extern s32 rt_socket_api[];

/* Calls the global net object's callback stored at offset 0x50, passing the incoming argument through. */
void rt_address_clear(s32 a0) {
    ((RtSocketApi *)rt_socket_api[0])->address_clear(a0);
}
