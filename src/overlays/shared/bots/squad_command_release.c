/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;

typedef struct SquadCommand SquadCommand;
struct SquadCommand {
    char _p0[0xC];
    s32 start_frame;
    s32 claimer;
};

/* If the command is claimed by claimer, releases the claim; when restart_timer is set the
   command's start time is reset to the current frame. */
void squad_command_release(s32 claimer, SquadCommand *command, s32 restart_timer) {
    if ((command != NULL) && (command->claimer == claimer)) {
        command->claimer = 0;
        if (restart_timer != 0) {
            command->start_frame = game_frame_count;
        }
    }
}
