/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x10C];
    f32 f10C;
} Motion4D6DD8;

typedef struct {
    u8 pad[0x2F00];
    Motion4D6DD8 *f2F00;
} Body4D6DD8;

typedef struct {
    u8 pad[0x278];
    f32 f278;
    u8 pad27C[0x3C];
    Body4D6DD8 *f2B8;
} Rider4D6DD8;

typedef struct {
    u8 pad[0x138];
    s32 loop_sound_handle;
    u8 pad13C[0x11C];
    f32 bob_speed;
    u8 pad25C[0xC];
    Rider4D6DD8 *rider_record;
} BobbingVehicleVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby4D6DD8;

extern f32 math_approach_accel(f32 *pos, f32 *vel, f32 target, f32 step, f32 accel, f32 max_speed);
extern f32 math_approach(f32 *value, f32 target, f32 step);
extern s32 sound_is_playing_on_moby_pal(void *, s16);
extern void sound_keep_playing_on_moby(s32 *, void *, s32);
extern char *sound_from_handle(s16);
extern void sound_stop_handle(s32);

/* Bobs a ridden object's height on its rider's speed, with a looping sound while it moves. */
void vehicle_update_bob(u8 *moby) {
    BobbingVehicleVars *data = *(BobbingVehicleVars **)(moby + 0xAC);
    Rider4D6DD8 *rider;
    f32 extra = 0.0f;
    f32 height;
    f32 speed;
    s32 moving;
    char *sound;

    rider = data->rider_record;
    if (rider && rider->f2B8) {
        speed = rider->f2B8->f2F00->f10C;
        moving = 0;
        if (speed > 0.01f) {
            moving = 1;
        } else if (speed < -0.01f) {
            extra = 4.5f;
            moving = 1;
        }
        height = vu0_load_f((f32 *)(moby + 0x18));
        if (moving) {
            f32 rate = fabs_asm(speed) * 6.0f;

            math_approach_accel(&height, &data->bob_speed, extra + vu0_load_f(&rider->f278), 0.0024000001f, rate * 0.00040000002f, rate * 0.020000001f);
            ((Moby4D6DD8 *)moby)->pos = vu0_set_zf(((Moby4D6DD8 *)moby)->pos, height);
            if (data->loop_sound_handle == -1 || !sound_is_playing_on_moby_pal(moby, data->loop_sound_handle)) {
                data->loop_sound_handle = -1;
                sound_keep_playing_on_moby(&data->loop_sound_handle, moby, 5);
            }
        } else if (data->bob_speed != 0.0f && height > 0.0f && height < 4.5f) {
            math_approach(&data->bob_speed, 0.0f, 0.0024000001f);
            ((Moby4D6DD8 *)moby)->pos = vu0_set_zf(((Moby4D6DD8 *)moby)->pos, height + data->bob_speed);
        } else {
            sound = sound_from_handle(data->loop_sound_handle);
            if (sound && moby == *(u8 **)(sound + 0x1C) && *(u8 *)(sound + 0x10)) {
                sound_stop_handle(data->loop_sound_handle);
                data->loop_sound_handle = -1;
            }
            data->bob_speed = 0.0f;
        }
    } else if (data->bob_speed > 0.0f) {
        data->bob_speed = 0.0f;
    }
}
