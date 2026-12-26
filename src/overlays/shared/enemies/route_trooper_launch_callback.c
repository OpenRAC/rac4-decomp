/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"
typedef struct { u8 unknown[0x9C]; s32 field_9C; } ChildView;
typedef struct { u8 unknown[0xAC]; ChildView *vars; } ObjectView;
void moby_jump_sync_anim(void *, f32, f32, f32);
void func_00591BD8(void *, u8, s32);

/* Action callback for a trooper's launch: on event 1 calls `moby_jump_sync_anim` with 0, 15 and 30;
   on event 4 clears vars+0x9C and returns to state 3, mode 3. Always returns 1. */
s32 route_trooper_launch_callback(ObjectView *moby, s32 event)
{
    ChildView *vars = moby->vars;
    switch (event) {
    case 1:
        moby_jump_sync_anim(moby, 0.0f, 15.0f, 30.0f);
        break;
    case 4:
        vars->field_9C = 0;
        func_00591BD8(moby, 3, 3);
        break;
    }
    return 1;
}
