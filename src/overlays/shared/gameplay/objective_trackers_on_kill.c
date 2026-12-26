#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef void (*ActionCallback)();
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern void objective_tracker_count_kill(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern unsigned char *moby_active_list_head;

/* Passes a kill to every class 0x2682 objective tracker in the list, then calls the callbacks of
   classes 0x26C1 and 0x26C2 when present. */
void objective_trackers_on_kill(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    unsigned char *moby = moby_active_list_head;
    ActionCallback *callback;
    if (moby != 0) {
        do {
            if (*(short *)(moby + 0xBC) == 0x2682) {
                objective_tracker_count_kill(moby, arg0, arg1, arg2, arg3, arg4, arg5);
            }
            moby = *(unsigned char **)(moby + 0x28);
        } while (moby != 0);
    }
    callback = func_L00_005DEBD0(0x26C1, 0, 8);
    if (callback != 0 && *callback != 0) {
        (*callback)();
    }
    callback = func_L00_005DEBD0(0x26C2, 0, 8);
    if (callback != 0 && *callback != 0) {
        (*callback)();
    }
}
