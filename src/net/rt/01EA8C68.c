#include "net_address.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x64];
    s32 (*f64)(void *, const void *);
} Type1;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x64. */
s32 func_01EA8C68(void *out, const void *address) {
    return ((Type1 *)rt_socket_api[0])->f64(out, address);
}
