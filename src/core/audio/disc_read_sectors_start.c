#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 snd_cd_read(s32 arg0, s32 arg1, s32 arg2, void *arg3);
extern u8 disc_read_spindle_control;
extern s32 level_file_load_wait_frames_short;
extern s32 disc_spindle_control_before_retry_short;

/* Clears two globals, writes 0xDEADBEEF through the pointer at arg0[0], clears the header of the block at arg1, calls `snd_cd_read` with the words of arg0 and returns whether it returned nonzero. */
s32 disc_read_sectors_start(s32 *arg0, u8 *arg1) {
    u8 flag;

    level_file_load_wait_frames_short = 0;
    disc_spindle_control_before_retry_short = 0;
    *(u32 *)arg0[0] = 0xDEADBEEF;
    arg1[4] = 0;
    flag = disc_read_spindle_control;
    arg1[6] = 0;
    arg1[5] = flag;
    arg1[7] = 0;
    *(s32 *)arg1 = 0;
    return snd_cd_read(arg0[1], arg0[2], arg0[0], arg1 + 4) != 0;
}
