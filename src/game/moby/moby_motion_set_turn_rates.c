#include "common.h"
#include "names/game.h"

extern void *moby_get_motion_vars(void);

typedef struct {
    u8 padding[0xC0];
    f32 f_0xC0;
    f32 f_0xC4;
    f32 f_0xC8;
} Type1;

// Store float arguments to structure fields
s32 moby_motion_set_turn_rates(f32 fparg0, f32 fparg1, f32 fparg2) {
    Type1 *temp_v0;

    temp_v0 = (Type1 *)moby_get_motion_vars();
    if (temp_v0 == NULL) {
        return 0;
    }
    temp_v0->f_0xC0 = fparg0;
    temp_v0->f_0xC4 = fparg1;
    temp_v0->f_0xC8 = fparg2;
    return 1;
}
