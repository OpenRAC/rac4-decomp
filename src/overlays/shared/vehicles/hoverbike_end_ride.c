#include "common.h"
#include "names/levels.h"

extern void func_L01_00520C50(s32, s32);
extern void moby_set_state_level(void *, s32, s32);

// Reset the owner's +0x1CD slot (releasing it unless it is 0x40 or 0x7F),
// clear +0x200, set +0x1CC to 0x1E and move the object to state 5 (-1).
void hoverbike_end_ride(void *object, void *owner) {
    if (*(u8 *)(owner + 0x1CD) != 0x40 && *(u8 *)(owner + 0x1CD) != 0x7F)
        func_L01_00520C50(*(u8 *)(owner + 0x1CD), 0);
    *(u8 *)(owner + 0x200) = 0;
    *(u8 *)(owner + 0x1CD) = 0x40;
    moby_set_state_level(object, 5, -1);
    *(u8 *)(owner + 0x1CC) = 0x1E;
}
