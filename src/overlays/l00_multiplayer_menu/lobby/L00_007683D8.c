#include "common.h"
#include "names/level_00.h"
extern void *mp_session;
/* Reply handler for the leadership transfer request: clears its busy flag in the clan object and
   stores the reply's result code. */
void func_L00_007683D8(void *reply) {
    void *clan;

    clan = (*(void **)((u8 *)mp_session + 0x3C));
    (*(s8 *)((u8 *)(clan) + 0x70)) = 0;
    (*(s32 *)((u8 *)(clan) + 0x74)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
