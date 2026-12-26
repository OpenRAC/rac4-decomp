#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern f32 (**class_vtable_get(s16, s32, s32))(void *);
/* Returns 1 when every moby listed in the pvars reports a value of at least 1 through its
   class's interface 5, and 0 otherwise. */
s32 linked_mobys_are_complete(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    for (i = 0; i < *(s32 *)(vars + 0x8C); i++) {
        u8 **p = (u8 **)(vars + 0x6C);
        if ((*class_vtable_get(*(s16 *)(p[i] + 0xBC), 5, 0x10))(p[i]) < 1.0f) {
            return 0;
        }
    }
    return 1;
}
