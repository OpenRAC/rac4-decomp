/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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
    s32 f138;
    u8 pad13C[0x11C];
    f32 f258;
    u8 pad25C[0xC];
    Rider4D6DD8 *f268;
} Data4D6DD8;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby4D6DD8;

extern f32 math_approach_accel(f32 *pos, f32 *vel, f32 target, f32 step, f32 accel, f32 max_speed);
extern f32 math_approach(f32 *value, f32 target, f32 step);
extern s32 sound_is_playing_on_moby(void *, s16);
extern void func_004DFF28(s32 *, void *, s32);
extern char *sound_from_handle(s16);
extern void sound_stop_handle(s32);

/* Bobs a ridden object's height on its rider's speed, with a looping sound while it moves. */
void func_L01_004D6DD8(u8 *moby) {
    Data4D6DD8 *data = *(Data4D6DD8 **)(moby + 0xAC);
    Rider4D6DD8 *rider;
    f32 extra = 0.0f;
    f32 height;
    f32 speed;
    s32 moving;
    char *sound;

    rider = data->f268;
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

            math_approach_accel(&height, &data->f258, extra + vu0_load_f(&rider->f278), 0.0016666667f, rate * 0.00027777778f, rate * 0.016666668f);
            ((Moby4D6DD8 *)moby)->pos = vu0_set_zf(((Moby4D6DD8 *)moby)->pos, height);
            if (data->f138 == -1 || !sound_is_playing_on_moby(moby, data->f138)) {
                data->f138 = -1;
                func_004DFF28(&data->f138, moby, 5);
            }
        } else if (data->f258 != 0.0f && height > 0.0f && height < 4.5f) {
            math_approach(&data->f258, 0.0f, 0.0016666667f);
            ((Moby4D6DD8 *)moby)->pos = vu0_set_zf(((Moby4D6DD8 *)moby)->pos, height + data->f258);
        } else {
            sound = sound_from_handle(data->f138);
            if (sound && moby == *(u8 **)(sound + 0x1C) && *(u8 *)(sound + 0x10)) {
                sound_stop_handle(data->f138);
                data->f138 = -1;
            }
            data->f258 = 0.0f;
        }
    } else if (data->f258 > 0.0f) {
        data->f258 = 0.0f;
    }
}
