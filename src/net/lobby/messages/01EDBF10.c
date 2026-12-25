#include "common.h"

// func_01EDBF10: calls the registered callback in D_001BCA80 with the 4th argument and D_001BC888, then returns 104.
extern void (*D_001BCA80[])(s32, s32);
extern s32 D_001BC888[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 104, probably the size of the reply. */
s32 func_01EDBF10(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fn)(s32, s32) = D_001BCA80[0];

    if (fn != 0) {
        fn(reply, D_001BC888[0]);
    }
    return 104;
}
