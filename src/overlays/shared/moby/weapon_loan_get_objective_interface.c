#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

void *weapon_loan_objective_interface[2] = {NULL, NULL};

/* For selector 17, stores 12 in *size and returns the address of the empty function table at
   `weapon_loan_objective_interface`; otherwise returns 0. */
s32 weapon_loan_get_objective_interface(s32 unused, s32 selector, u32 *size) {
    if (selector == 17) {
        *size = 12;
        return (u32)weapon_loan_objective_interface;
    }
    return 0;
}
