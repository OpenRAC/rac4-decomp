/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 func_01EF0550();

/* Frees a block through the heap. */
s32 func_01F07720(s32 arg0) {
    s32 result = web_get_heap();
    return func_01EF0550(result, arg0);
}
