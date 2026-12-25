/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
};

extern s32 (*D_00169D44)(s32, s32);
extern s32 D_00169D4C[];

/* Sets D_00169D4C to 1, calls the one-shot callback in D_00169D44 with two words of the message,
   and clears it. */
void net_run_pending_callback(Type1 *message) {
    D_00169D4C[0] = 1;
    if (D_00169D44 != NULL) {
        D_00169D44(message->f0, message->f10);
    }
    D_00169D44 = NULL;
}
