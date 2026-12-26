/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_0057EE00(s32);

/* Passes its second argument to func_0057EE00 and returns the result. */
s32 effect_detach_owner_forward(s32 a0, s32 value) {
    return func_0057EE00(value);
}
