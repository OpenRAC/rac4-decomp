#include "common.h"
#include "names/resident_data.h"

extern void func_00152968(s32);
s32 voice_headset_handle = 0;
s32 D_0021E024 = 0;

/* Issues the queued value once when the pending flag is 1 and the value is not -1, then clears the flag. */
void func_00161528(void) {
    s32 temp_a0;

    if (D_0021E024 == 1) {
        temp_a0 = voice_headset_handle;
        if (temp_a0 != -1) {
            func_00152968(temp_a0);
            D_0021E024 = 0;
        }
    }
}
