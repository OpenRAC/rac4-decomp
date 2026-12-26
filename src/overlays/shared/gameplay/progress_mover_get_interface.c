#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void progress_mover_get_progress(void);
extern void progress_mover_is_complete(void);
void *progress_mover_progress_interface[2] = {(void *)progress_mover_get_progress, (void *)progress_mover_is_complete};

/* For interface id 20, stores 8 in the size output and returns the progress mover's function
   table (progress and is-complete); returns 0 otherwise. */
s32 progress_mover_get_interface(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 20) {
        *size_out = 8;
        return (u32)progress_mover_progress_interface;
    }
    return 0;
}
