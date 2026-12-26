#include "common.h"
#include "names/levels.h"

// Map the moby class id to another id (-1 when the class is not listed).

typedef struct PickupPvars {
    char _p0[0xF0];
    s32 item_id;
} PickupPvars;

typedef struct Moby {
    char _p0[0xAC];
    PickupPvars *pvars;
    char _pB0[0xBC - 0xB0];
    s16 class_id;
} Moby;

extern s32 pickup_item_to_display_class(s32 arg0);

/* Maps a pickup's class to another id (class 0x1F1E derives it from pvar +0xF0); returns -1 for
   unlisted classes. */
s32 pickup_get_display_class(Moby *pickup) {
    PickupPvars *pvars = pickup->pvars;

    switch (pickup->class_id) {
    case 0x1ABA: return 0x108A;
    case 0x1ABB: return 0x1089;
    case 0x1ABC: return 0x1096;
    case 0x1ABD: return 0x1087;
    case 0x1ABE: return 0x10A4;
    case 0x1ABF: return 0x10A5;
    case 0x1AC0: return 0x10A7;
    case 0x1AC1: return 0x1098;
    case 0x1AF2: return 0x1AF3;
    case 0x1B09: return 0x1B0C;
    case 0x1B0A: return 0x1B0D;
    case 0x1B0B: return 0x1B0E;
    case 0x1F1E: return pickup_item_to_display_class(pvars->item_id);
    }
    return -1;
}
