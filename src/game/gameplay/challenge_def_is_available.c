#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x300];
    u8 f300;
    u8 pad301[3];
} MissionProgress;

extern void *challenge_def_get(s32 arg0);
extern s32 challenge_set_level_get(s32 arg0);
extern s32 challenge_is_available(void *arg0);
extern MissionProgress level_progress_short[];

// Return 0 for a zero arg or a gated entry; else whether `challenge_is_available` accepts the object at its 0x38.
s32 challenge_def_is_available(s32 arg0) {
    void *temp_v0;
    s32 rem;
    s32 flags;

    if (arg0 == 0) {
        return 0;
    }
    temp_v0 = challenge_def_get(arg0);
    if (*(s32 *)((u8 *)temp_v0 + 0x48) == -1) {
        rem = (challenge_set_level_get(*(s32 *)temp_v0) - 1) % 20;
        flags = ((MissionProgress *)(rem * 0x304 + (u8 *)level_progress_short))->f300;
        if (!((flags >> 3) & 1)) {
            return 0;
        }
    }
    return challenge_is_available((u8 *)temp_v0 + 0x38) != 0;
}
