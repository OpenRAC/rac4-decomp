#include "common.h"

/* Net: invokes the installed handler with the new payload and the connection state, then returns 144. */
extern int D_001BCA90[4];
extern int D_001BC898[4];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 144, probably the size of the reply. */
int func_01EDC060(int arg0, int arg1, int arg2, int reply) {
    int x = reply;
    if (D_001BCA90[0] != 0) {
        ((void (*)(int, int))D_001BCA90[0])(x, D_001BC898[0]);
    }
    return 0x90;
}
