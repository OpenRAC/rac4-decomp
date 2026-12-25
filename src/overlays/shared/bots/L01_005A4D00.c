/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

extern s32 game_frame_count;

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC];
    s32 fC;
    s32 f10;
};

/* If the command is claimed by claimer, releases the claim; when restart_timer is set the
   command's start time is reset to the current frame. */
void func_L01_005A4D00(s32 claimer, Type1 *command, s32 restart_timer) {
    if ((command != NULL) && (command->f10 == claimer)) {
        command->f10 = 0;
        if (restart_timer != 0) {
            command->fC = game_frame_count;
        }
    }
}
