/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct CancelCallback {
    s32 callback;
    s32 arg;
} CancelCallback;

/* Calls a cancel record's callback with its argument and returns 1 when it reports a stop, 0
   otherwise and for a null record. */
s32 cancel_check(CancelCallback *cancel) {
    s32 stop = 0;

    if (cancel) {
        stop = cancel->callback;
        stop = ((s32 (*)(s32))stop)(cancel->arg) != 0;
    }
    return stop;
}
