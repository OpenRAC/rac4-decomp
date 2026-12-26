#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void no_damage_objective_is_complete(void);
extern void no_damage_objective_is_failed(void);
void *no_damage_objective_status_interface[2] = {(void *)no_damage_objective_is_complete, (void *)no_damage_objective_is_failed};

/* For selector 17, stores 12 in *size and returns the address of the function table at
   `no_damage_objective_status_interface`; otherwise returns 0. */
s32 no_damage_objective_get_interface(s32 unused, s32 selector, u32 *size) {
    if (selector == 17) {
        *size = 12;
        return (u32)no_damage_objective_status_interface;
    }
    return 0;
}
