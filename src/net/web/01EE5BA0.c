/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 func_01EF0550();

/* Frees a page code block back to the web heap. */
s32 func_01EE5BA0(s32 block) {
    s32 result = web_get_heap();
    return func_01EF0550(result, block);
}
