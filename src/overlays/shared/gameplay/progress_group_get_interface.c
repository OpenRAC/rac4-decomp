#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void progress_group_get_progress(void);
extern void progress_group_is_complete(void);
void *progress_group_progress_interface[2] = {(void *)progress_group_get_progress, (void *)progress_group_is_complete};

/* Returns the two-method progress table for interface 20 and stores its size of 8; otherwise 0. */
s32 progress_group_get_interface(s32 unused, s32 interface_id, u32 *size) {
    if (interface_id == 20) {
        *size = 8;
        return (u32)progress_group_progress_interface;
    }
    return 0;
}
