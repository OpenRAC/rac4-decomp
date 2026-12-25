#include "common.h"
#include "names/game.h"

extern s8 D_23F2A7_[];
#define D_23F2A7 (D_23F2A7_[0])

/* Clears the message state's pending flag. */
void message_clear_pending(void) {
    D_23F2A7 = 0;
}
