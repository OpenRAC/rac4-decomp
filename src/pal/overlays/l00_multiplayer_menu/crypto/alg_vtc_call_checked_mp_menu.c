/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050C6D8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 unknown00[0xC];
    s32 (*call)(s32, s32, s32, s32, s32);
} MenuDispatchMethods;

typedef struct {
    u8 unknown00[0x10];
    const MenuDispatchMethods *methods;
    u8 unknown14[0xC];
    s32 context;
} MenuDispatcher;

extern s32 crypto_error_to_status(s32 status);

/* Calls the method at offset 0xC of the object table with its context; turns a failure into a
   status. */
s32 alg_vtc_call_checked_mp_menu(MenuDispatcher *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 status = self->methods->call(self->context, arg1, arg2, arg3, arg5);

    if (status != 0)
        return crypto_error_to_status(status);
    return status;
}
