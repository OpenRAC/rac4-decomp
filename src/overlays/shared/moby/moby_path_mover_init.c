/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"
typedef struct {
    s32 path;
    s32 other;
    f32 field_08;
    u8 unknown_0C[3];
    s8 field_0F;
    u8 unknown_10[4];
    f32 speed;
    f32 base_speed;
    f32 field_1C;
    u8 unknown_20[4];
    s32 field_24;
    u8 unknown_28[2];
    s16 stop_frames;
} ConfigView;
extern u32 moby_array;
s32 func_005315C0(void *);
s32 moby_path_mover_apply_point_event(void *, ConfigView *);
s32 func_0053C1C8(void *, s32, s32);

/* Checks that the path and the moving object are set (deleting itself if not), defaults the
   speeds and enters state 1. Returns 1 on success. */
s32 moby_path_mover_init(void * moby, ConfigView *vars)
{
    if (vars->other == -1) {
        func_005315C0(moby);
        return 0;
    }
    if (vars->path == -1) {
        func_005315C0(moby);
        return 0;
    }
    vars->field_0F = 0;
    if (vars->speed <= 0.0f) vars->speed = 1.0f;
    if (vars->base_speed <= 0.0f) vars->base_speed = 1.0f;
    vars->stop_frames = 0;
    vars->field_1C = vars->base_speed;
    vars->field_24 = 0;
    if (vars->field_08 > 0.0f) {
        *((s8 *)(*(u8 **)(moby_array + ((u32)vars->other << 8) + 0xAC) + 0x354)) = 1;
    }
    moby_path_mover_apply_point_event(moby, vars);
    func_0053C1C8(moby, 1, -1);
    return 1;
}
