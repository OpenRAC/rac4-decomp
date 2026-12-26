/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0xC];
    s32 (*fC)(void *, s32, s32, s32, s32);
} Operations;

typedef struct {
    char _p0[0x10];
    Operations *algorithm;
    char _p14[0xC];
    void *state;
} Object;

extern s32 crypto_error_to_status(s32);

/* Calls the method at +0xC of the object's algorithm on its state and returns 0 or the
   translated error. */
s32 alg_vtC_call_checked_b(Object *object, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 result = object->algorithm->fC(object->state, arg1, arg2, arg3, arg5);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return result;
}
