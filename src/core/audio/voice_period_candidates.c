/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 voice_period_table[];

/* Returns the table of candidate pitch periods and its length, 74. */
void voice_period_candidates(void **table, s32 *count) {
    *table = voice_period_table;
    *count = 0x4A;
}
