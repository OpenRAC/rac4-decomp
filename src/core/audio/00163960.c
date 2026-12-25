#include "common.h"

/* Completion callback that stores the result in the word the user data points to. */
void func_00163960(u32 result, u64 user_data) {
    s32 *out = ((s32 **)user_data)[1];
    if (result) {
        *out = result;
    } else {
        *out = 0;
    }
}
