#include "common.h"
#include "names/level_00.h"
extern void *mp_session;
/* Reply callback for the ignore add: ends the wait and stores the status at +0x20 of the ignore
   list. */
void func_L00_007716B8(void *reply) {
    void *ignore;

    ignore = (*(void **)((u8 *)mp_session + 0x4C));
    (*(s8 *)((u8 *)(ignore) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(ignore) + 0x20)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
