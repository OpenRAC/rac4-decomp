/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_00502550.c (02488f97). */
extern void *func_L00_00502050(void);

void *func_L00_00502020(s32 type) {
    if (type == 0x300) {
        return func_L00_00502050();
    }
    return NULL;
}
