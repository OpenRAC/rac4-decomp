#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00[0x50];
    void (*f50)(s32);
} Type1;

extern s32 rt_socket_api[];

/* Calls the global net object's callback stored at offset 0x50, passing the incoming argument through. */
void func_01EA8B78(s32 a0) {
    ((Type1 *)rt_socket_api[0])->f50(a0);
}
