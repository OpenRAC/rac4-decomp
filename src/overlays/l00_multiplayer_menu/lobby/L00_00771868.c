#include "common.h"
#include "names/level_00.h"
extern void *mp_session;
/* Reply callback for the ignore remove: ends the wait and stores the status at +0x28 of the
   ignore list. */
void func_L00_00771868(void *reply) {
    void *ignore;

    ignore = (*(void **)((u8 *)mp_session + 0x4C));
    (*(s8 *)((u8 *)(ignore) + 0x24)) = 0;
    (*(s32 *)((u8 *)(ignore) + 0x28)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
