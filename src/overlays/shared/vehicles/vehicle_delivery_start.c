#include "common.h"
#include "names/levels.h"

typedef s32 (*ActionCallback)(s32, s32, s32);
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);

/* Calls the function registered by the class 0x276E object with the last three arguments and
   returns its result, or 0 when there is none. */
// Dispatch to the function registered for this action.
s32 vehicle_delivery_start(s32 unused0, s32 arg1, s32 arg2, s32 arg3) {
    ActionCallback *callback = func_L00_005DEBD0(0x276E, 0, 4);
    if (callback == NULL) {
        return 0;
    }
    return (*callback)(arg1, arg2, arg3);
}
