#include "common.h"
#include "names/pal/levels.h"

extern s32 D_0039D230[];

/* Returns 1 when the slot has no live moby or its moby is not of class 0x20AB. */
s32 tracked_moby_slot_lacks_20ab(s32 index) {
    s32 address;
    u8 kind;

    address = D_0039D230[index];
    if (address == 0) {
        goto accepted;
    }
    kind = *(u8 *)((u8 *)address + 0x20);
    if (kind == 0xFE) {
        goto accepted;
    }
    if (kind == 0xFD) {
        goto accepted_kind;
    }
    goto check_class;
accepted_kind:
accepted:
    return 1;
check_class:
    return *(s16 *)(address + 0xBC) != 0x20AB;
}
