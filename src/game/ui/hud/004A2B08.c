#include "common.h"

/* Sets the loader to state 8, which its update turns back to idle once the disc is free. */
s32 func_004A2B08(s32 *state) {
    *state = 8;
    return 1;
}
