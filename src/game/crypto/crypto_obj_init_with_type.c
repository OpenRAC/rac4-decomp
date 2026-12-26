/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 crypto_obj_validate_resident(void *arg0);
s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);

/* Validates the crypto object a0, calls the getter get with a local pointer (0x205 when it
 * returns 0) and passes that pointer and a2 to `alg_call_init_if_unset`. Returns the first error code,
 * otherwise `alg_call_init_if_unset`'s result. */
s32 crypto_obj_init_with_type(void *obj, s32 (*get)(void *), s32 arg)
{
    void *value;
    s32 err;

    err = crypto_obj_validate_resident(obj);
    if (err != 0) {
        return err;
    }
    if (get(&value) == 0) {
        return 0x205;
    }
    return alg_call_init_if_unset(obj, value, arg);
}
