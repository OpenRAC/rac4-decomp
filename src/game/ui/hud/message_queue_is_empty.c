#include "common.h"
#include "names/game.h"

extern s16 D_23F2AC_[];
#define D_23F2AC (D_23F2AC_[0])

/* Returns 1 when no message is queued. */
s32 message_queue_is_empty(void) {
    return D_23F2AC < 1;
}
