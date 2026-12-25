#include "common.h"
#include "names/levels.h"

// Return the 64-bit value at state times 13.

/* Returns the 64-bit thread id times 13, the hash of the error table. */
s64 err_thread_hash(s64 *state) {
    return *state * 13;
}
