#include "common.h"
#include "names/levels.h"

/* Clears bit 0 of the flags halfword, copies a word from the source record, sets the state word to 1, then calls the helper and releases the object when its code is in range. */
extern void func_L00_005DD4A0(void *);
extern s32 moby_pool_release(void *object);

/* Marks a crate broken: clears bit 0 of its flags, sets state 7 and the broken flag, and for
   classes 0x1F7, 0x1F8 and 0x1FA calls one more handler. */
void crate_set_broken(u8 *crate) {
    u8 *pvars = *(u8 **)(crate + 0xAC);
    u8 *crate_class = *(u8 **)(crate + 0x24);
    u16 class_id;

    *(u16 *)(crate + 0x34) &= 0xFFFE;
    *(s32 *)(crate + 0x98) = *(s32 *)(crate_class + 0x10);
    *(s32 *)(pvars + 0x224) = 1;
    crate[0x20] = 7;
    moby_pool_release(crate);
    class_id = *(u16 *)(crate + 0xBC);
    if ((u32)(class_id - 0x1F7) < 2 || (s16)class_id == 0x1FA) {
        func_L00_005DD4A0(crate);
    }
}
