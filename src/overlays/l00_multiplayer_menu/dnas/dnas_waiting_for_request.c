#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_request_waiters[];
#define D_00498C94 (D_00498C94[0])

/* Returns whether any thread is waiting for a request. */
s32 dnas_waiting_for_request(void) {
    return dnas_request_waiters > 0;
}
