#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void challenge_counter_is_complete(void);
extern void func_L01_004E4548(void);
void *challenge_counter_objective_interface[2] = {(void *)challenge_counter_is_complete, (void *)func_L01_004E4548};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 otherwise. */
s32 challenge_counter_get_interface(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)challenge_counter_objective_interface;
    }
    return 0;
}
