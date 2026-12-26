/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void *capture_point_progress_interface;

/* For data id 12 stores 40 through the third argument and returns the address of the block at
   `capture_point_progress_interface`; returns 0 for any other id. */
int capture_point_progress_interface_get(int a1, int data_id, u32 *size_out)
{
    if (data_id != 12)
        return 0;
    *size_out = 40;
    return (unsigned int)&capture_point_progress_interface;
}
