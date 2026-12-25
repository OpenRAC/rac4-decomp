#include "common.h"

extern s32 D_001BCA4C[];
extern s32 D_001BC854[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 28, probably the size of the reply. */
/* Calls the network callback registered in D_001BCA4C (if any) with the 4th argument
   and the value from D_001BC854, then returns 28. */
s32 func_01EDBD10(s32 a0, s32 a1, s32 a2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))D_001BCA4C[0];
    if (fp) {
        fp(reply, D_001BC854[0]);
    }
    return 28;
}
