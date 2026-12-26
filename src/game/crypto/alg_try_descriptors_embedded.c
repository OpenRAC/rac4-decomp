/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 alg_try_descriptors(char *a0, char *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);

/* Tries the algorithm descriptors on the sub-object at +0x10 for encryption (mode 1) and, on
   success, records it at +8. */
s32 alg_try_descriptors_embedded(char *object, s32 arg1, s32 arg2, s32 arg3)
{
    char *state = object + 0x10;
    s32 result = alg_try_descriptors(object, state, 1, arg1, *(s32 *)(object + 0x2C), arg2, arg3);

    if (result == 0) {
        *(s32 *)(object + 8) = (s32)state;
    }
    return result;
}
