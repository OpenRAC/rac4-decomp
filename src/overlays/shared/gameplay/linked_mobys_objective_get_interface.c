#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void linked_mobys_are_complete(void);
extern void func_L01_004D9280(void);
void *linked_mobys_objective_interface[2] = {(void *)linked_mobys_are_complete, (void *)func_L01_004D9280};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 for any other id. */
s32 linked_mobys_objective_get_interface(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)linked_mobys_objective_interface;
    }
    return 0;
}
