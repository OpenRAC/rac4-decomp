/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"

typedef s32 (*Callback)(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern Callback *class_vtable_get(s32, s32, s32);

s32 ribbon_moby_request_spawn(s32 unused, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) STACK_ARGS;

/* Spawns a ribbon through the hook of class 0x2018, with everything but the first argument; returns 0 when there
   is no hook. */
s32 ribbon_moby_request_spawn(s32 unused, s32 first, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9)
{
    Callback *callback = class_vtable_get(0x2018, 0, 0x10);

    if (callback == 0) {
        return 0;
    }
    return (*callback)(first, a2, a3, a4, a5, a6, a7, a8, a9);
}
