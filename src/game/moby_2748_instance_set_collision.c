/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct MobyClass { char _p0[0x10]; s32 f10; } MobyClass;
typedef struct Moby { char _p0[0x20]; u8 state; char _p21[3]; MobyClass *moby_class; char _p28[0x98 - 0x28]; s32 f98; char _p9C[0xBC - 0x9C]; s16 class_id; } Moby;
Moby *moby_2748_instance;

/* For the live class 0x2748 moby at `moby_2748_instance`, restores the word at 0x98 from its class data
   when enable is nonzero, or clears it, which probably turns its collision on or off. */
void moby_2748_instance_set_collision(s32 enable) {
    Moby *moby = moby_2748_instance;
    if (moby != NULL && moby->state != 0xFE && moby->state != 0xFD && moby->class_id == 0x2748) {
        if (enable != 0) {
            moby->f98 = moby->moby_class->f10;
        } else {
            moby->f98 = 0;
        }
    }
}
