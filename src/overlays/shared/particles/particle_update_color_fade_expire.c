#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);
extern void color_fade_alpha(void *, s32);
extern void func_L00_00607960(void *);
s32 D_0021ED70 = 0;

// Update the entry's +4 data, then release it when the check on +0xA passes.
void particle_update_color_fade_expire(u8 *entry) {
    color_fade_alpha(entry + 4, D_0021ED70);
    if (func_L00_005BC9B8(entry + 0xA) != 0) {
        func_L00_00607960(entry);
    }
}
