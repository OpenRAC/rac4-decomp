/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 func_01EF0550();

/* Frees a factory registry block to the default heap. */
s32 func_01EF2DF4(s32 block) {
    s32 result = web_get_heap();
    return func_01EF0550(result, block);
}
