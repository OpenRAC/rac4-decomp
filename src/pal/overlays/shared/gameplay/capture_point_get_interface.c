/* cflags: -G16 */
#include "pal/l01_0046DD08.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    PalObjectQueryCallbacks base;
    u8 pad08[8];
} DispatchBlock;

extern u8 capture_point_interface[];

static DispatchBlock capture_point_control_interface = {{node_control_get_progress, NULL}, {0}};
static PalObjectQueryCallbacks capture_point_progress_callbacks = {node_control_get_progress, node_control_is_complete};

/* Returns the capture point's table for interface 0, 5 or 20 and stores its size; NULL
   otherwise. */
void *capture_point_get_interface(void *unused, s32 interface_id, s32 *size)
{
    switch (interface_id) {
    case 5:
        *size = sizeof(capture_point_control_interface);
        return &capture_point_control_interface;
    case 20:
        *size = sizeof(capture_point_progress_callbacks);
        return &capture_point_progress_callbacks;
    case 0:
        *size = 36;
        return capture_point_interface;
    default:
        return NULL;
    }
}
