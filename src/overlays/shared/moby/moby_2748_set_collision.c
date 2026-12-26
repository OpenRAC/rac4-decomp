/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct MobyClass { char _p0[0x10]; s32 collision; } MobyClass;
typedef struct MobyView { char _p0[0x20]; u8 state; char _p21[3]; MobyClass *class_data; char _p28[0x98 - 0x28]; s32 collision; char _p9C[0xBC - 0x9C]; s16 class_id; } MobyView;
MobyView *moby_2748_instance;
/* When `moby_2748_instance` holds a live moby of class 0x2748, restores the pointer at +0x98 from its
   class data (probably collision) if enable is set, and clears it otherwise. */
void moby_2748_set_collision(s32 enable) {
    MobyView *moby = moby_2748_instance;
    if (moby != NULL && moby->state != 0xFE && moby->state != 0xFD && moby->class_id == 0x2748) {
        if (enable != 0) {
            moby->collision = moby->class_data->collision;
        } else {
            moby->collision = 0;
        }
    }
}
