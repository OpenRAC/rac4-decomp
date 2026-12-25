/* cflags: -mno-split-addresses */
#include "pal/spawn_slot.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *moby_array[];

extern s32 func_004730F8(u8 *);
extern void func_L01_0056E360(u8 *, SpawnSlot *);
extern void func_L01_0056FE58(u8 *, s32, SpawnSlot *, u8 *, u8 *);
extern s32 moby_list_add(u8 *, u8 *);
extern u8 *func_L01_0058CEA0(s32);
extern s32 func_L01_0059C740(vu0_q value);

// PAL version of func_L01_0056C6C0: spawn (or reuse) the object of a spawn point; the
// count copied from +0x1A0 to +0x1A2 is converted to 50 Hz ((n * 5 + 2) / 6).
u8 *func_L01_0056F280(vu0_q position, SpawnRotation rotation, SpawnSlot *entry, u8 *wave, u8 *squad) {
    u8 *moby;
    s32 class_id;

    if (entry->f4 != -1) {
        moby = moby_array[0] + (entry->f4 << 8);
        if (func_004730F8(moby) == 0) {
            moby_list_add(squad + 0xD0, moby);
        }
    } else {
        class_id = entry->f0;
        if (class_id == 0x253B) {
            class_id = 0x99C;
        }
        moby = func_L01_0058CEA0(class_id);
        if (moby != 0) {
        *(vu0_q *)(moby + 0x10) = position;
        *(SpawnRotation *)(moby + 0xF0) = rotation;
        if (func_L01_0059C740(position) != 0) {
            *(u16 *)(moby + 0x34) &= 0xFF7F;
        } else {
            *(u16 *)(moby + 0x34) |= 0x80;
        }
        entry->f18 = moby;
        moby_list_add(squad + 0xD0, moby);
        }
    }
    if (moby != 0) {
        func_L01_0056FE58(moby, entry->f4 != -1, entry, wave, squad);
        func_L01_0056E360(wave, entry);
        *(u16 *)(wave + 0x1A2) = (*(s16 *)(wave + 0x1A0) * 5 + 2) / 6;
    }
    return moby;
}
