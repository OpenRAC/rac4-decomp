#include "common.h"
#include "names/game.h"

extern void *challenge_set_get(s32 arg0);
extern void *challenge_def_get(s32 arg0);

/* Looks up a record through two helpers, stores its first word through arg1 when non-null, and returns arg0 minus its word at +0x10. */
s32 challenge_id_get_set_index(s32 arg0, s32 *arg1) {
    u8 *temp;

    temp = challenge_set_get(*(s32 *)challenge_def_get(arg0));
    if (arg1 != 0) {
        *arg1 = *(s32 *)temp;
    }
    return arg0 - *(s32 *)(temp + 0x10);
}
