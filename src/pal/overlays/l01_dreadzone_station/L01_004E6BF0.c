#include "dreadzone_station_target.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    DreadzoneTargetVars base;
    u8 pad58[0xF0 - 0x58];
    f32 angularVelocity;
} SpinningTargetVars;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0x31 - 0x21];
    u8 active;
    u8 pad32[0x60 - 0x32];
    u32 color;
    u8 pad64[0xAC - 0x64];
    SpinningTargetVars *data;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} SpinningTarget;

extern s32 game_frame_count;
extern f32 func_L01_004E6DB8(DreadzoneTarget *object);
extern u32 func_00454480(u32 from, u32 to, f32 blend);
extern f32 func_00454328(f32 angle, f32 step);
extern f32 func_00475FB0(f32 first, f32 last, f32 fraction);
extern f32 func_004767E0__pal(f32 *pos, f32 target, f32 *vel, f32 step,
                             f32 accel, f32 maxSpeed, s32 mode);

/* Pulse the target color over 50 frames and scale spin speed with depletion. */
void func_L01_004E6BF0(void *arg)
{
    SpinningTarget *object = arg;
    SpinningTargetVars *vars = object->data;
    u32 from, to, color;
    u8 mode, currentMode;
    f32 blend;

    if (object->active == 0)
        return;

    func_L01_004E6DB8(arg);
    mode = object->mode;
    if (mode == 3) {
        from = 0xFF00FF00;
        to = 0x4F004F00;
    } else if (mode == 2) {
        from = 0xFF7FFF7F;
        to = 0x4F4F4F4F;
    } else {
        from = 0x4F0000FF;
        to = 0x1F00004F;
    }

    blend = fabs_asm(1.0f - (f32)(game_frame_count % 50) / 25.0f);
    color = func_00454480(from, to, blend);
    currentMode = object->mode;
    object->color = color;
    if (currentMode != 1) {
        f32 target = func_00454328(object->yaw, 50.2654839f);
        f32 speed = func_00475FB0(0.0f, 1440.0f, func_L01_004E6DB8(arg));

        func_004767E0__pal(&object->yaw, target, &vars->angularVelocity,
                           0.0100530973f, 0.0100530973f,
                           speed * 0.0174532924f * 0.0200000014f, -1);
    }
}
