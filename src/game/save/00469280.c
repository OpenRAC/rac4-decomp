#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_state[];

/* Check if `memcard_state`[0x1C4/4] < 3 and `memcard_state`[0x1CC/4] < 0, return *arg0 or -1 */
s32 func_00469280(s32 *arg0) {
    if (memcard_state[0x1C4 / 4] < 3 && memcard_state[0x1CC / 4] < 0) {
        return *arg0;
    }
    return -1;
}
