#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void weapon_loan_deactivate(void);
extern void weapon_loan_activate(void);
void *weapon_loan_activation_interface[2] = {(void *)weapon_loan_deactivate, (void *)weapon_loan_activate};

/* For selector 19, stores 12 in *size and returns the table of the weapon loan controller's
   deactivate and activate handlers; otherwise returns 0. */
s32 weapon_loan_get_interface(s32 unused, s32 selector, u32 *size) {
    if (selector == 19) {
        *size = 12;
        return (u32)weapon_loan_activation_interface;
    }
    return 0;
}
