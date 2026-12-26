#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_clan_screen_vtable[];
s32 mp_screen_destroy();

/* Destroys the clan screen through the base screen destructor. */
s64 mp_clan_screen_destroy(char * arg0) {
    *(s32 *)(arg0+88) = (s32)mp_clan_screen_vtable;
    return mp_screen_destroy(arg0);
}
