/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 dme_join_timeout_ms;

/* Stores its argument in the global at `dme_join_timeout_ms`. */
void func_01EA01F0(s32 value) {
    dme_join_timeout_ms = value;
}
