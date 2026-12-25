#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x3C];
    s32 (*f3C)();
} Type1;

extern s32 rt_socket_api[];

/* Returns the result of the global net object's callback stored at offset 0x3C. */
s32 func_01EA7D98(void) {
    return ((Type1 *)rt_socket_api[0])->f3C();
}
