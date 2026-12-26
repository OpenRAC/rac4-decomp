#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void capture_area_objective_is_complete(void);
extern void capture_area_objective_is_failed(void);
void *capture_area_objective_interface[2] = {(void *)capture_area_objective_is_complete, (void *)capture_area_objective_is_failed};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 otherwise. */
s32 capture_area_objective_get_interface(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)capture_area_objective_interface;
    }
    return 0;
}
