#include "common.h"
#include "names/levels.h"

// Call `weapon_pad_delete_display`(moby) when pvar+0x18 is set, then store item/item_extra at pvar+0x10/+0x14.

typedef struct WeaponPadPvars {
    char _p0[0x10];
    s32 item;
    s32 item_extra;
    s32 f18;
} WeaponPadPvars;

typedef struct Moby {
    char _p0[0xAC];
    WeaponPadPvars *pvars;
} Moby;

extern void weapon_pad_delete_display(Moby *arg0);

/* Removes the pad's display mobys if present, then stores a new item and a second value in its
   pvars. */
void weapon_pad_set_item(Moby *pad, s32 item, s32 item_extra) {
    WeaponPadPvars *pvars = pad->pvars;

    if (pvars->f18 != 0) {
        weapon_pad_delete_display(pad);
    }
    pvars->item = item;
    pvars->item_extra = item_extra;
}
