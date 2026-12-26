#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

extern void *class_vtable_get(s32 a, s32 b, s32 c);
extern u8 (*D_L08_00222714)[256];
extern s32 moby_group_max_l08;
extern u16 *moby_group_lists_l08[];

/* Returns 1 when any moby of group a has a class callback (slot +0x14) that returns nonzero,
   else 0; -1 gives 0. */
s32 moby_group_any_callback_true(s32 group) {
    u16 *id_ptr;
    u8 *moby;
    s32 (**vtable)(u8 *);

    if (group == -1) {
        return 0;
    }
    id_ptr = moby_group_lists_l08[group];
    if ((group & 0xFF) != 0xFF && moby_group_max_l08 >= group && id_ptr != 0) {
        do {
            moby = D_L08_00222714[*id_ptr & 0x7FFF];
            if (moby == 0) {
                break;
            }
            vtable = class_vtable_get(*(s16 *)(moby + 0xBC), 0xC, 0x28);
            if (vtable != 0) {
                if (vtable[5](moby) != 0) {
                    return 1;
                }
            }
            id_ptr += 1;
            if ((group & 0xFF) == 0xFF) {
                break;
            }
            if (moby_group_max_l08 < group) {
                return 0;
            }
            if (id_ptr == 0) {
                return 0;
            }
        } while ((s16)id_ptr[-1] >= 0 || id_ptr == moby_group_lists_l08[group]);
    }
    return 0;
}
