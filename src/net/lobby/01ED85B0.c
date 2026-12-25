/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern s32 func_01ED8528();

/* Returns the table entry of the next pending field, or 0. */
s32 *func_01ED85B0(void *cursor) {
    s32 id;

    if (cursor == 0) {
        return 0;
    }
    id = func_01ED8528();
    if (id == 0xFFFF) {
        return 0;
    }
    return ((s32 **)(*(u32 *)((u8 *)*(void **)((u8 *)cursor + 4) + 8)))[id];
}
