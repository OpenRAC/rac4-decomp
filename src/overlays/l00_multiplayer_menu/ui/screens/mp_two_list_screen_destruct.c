#include "common.h"
#include "names/levels.h"

extern u8 D_004C0688[];
s32 mp_screen_destroy();

/* Restores this screen's method table D_004C0688 and runs the shared menu destructor. */
s64 mp_two_list_screen_destruct(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004C0688;
    return mp_screen_destroy(menu);
}
