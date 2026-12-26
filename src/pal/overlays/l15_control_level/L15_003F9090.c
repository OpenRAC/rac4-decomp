/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    char _p0[0x64];
    f32 amount;
    s32 want;
    char _p6C[4];
    u8 active;
} Data;
typedef struct {
    vu0_q bounding_sphere;
    char _p10[0x10];
    u8 state;
    char _p21[0x8B];
    Data *data;
    char _pB0[0xE];
    u8 flags;
} Moby;

extern vu0_q zero_vector;
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_L15_003F9360(Moby *);
extern void moby_set_eased_height(Moby *);

/* Blows the moby up with an effect when it is active and hit, and otherwise drives its state from the
   wanted state, easing its amount up or down. */
void func_L15_003F9090(Moby *moby) {
    Data *data;

    if (moby->state == 0) {
        func_L15_003F9360(moby);
    }
    data = moby->data;
    if (data->active != 0 && (moby->flags & 4)) {
        sound_play_moby_pal(0, 0, moby);
        explosion_spawn(vu0_scale_xyz(vu0_scale_xyz(moby->bounding_sphere, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000)),
                      0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector);
        moby_delete_pal(moby);
        return;
    }
    switch (moby->state) {
    case 1:
        if (data->want == 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (data->want == 1) {
            func_00474368(moby, 4, -1);
        } else {
            data->amount += 0.048f;
            if (data->amount >= 1.0f) {
                data->amount = 1.0f;
                func_00474368(moby, 3, -1);
            }
            moby_set_eased_height(moby);
        }
        break;
    case 3:
        if (data->want == 1) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (data->want == 0) {
            func_00474368(moby, 2, -1);
        } else {
            data->amount -= 0.048f;
            if (data->amount <= 0.0f) {
                data->amount = 0.0f;
                func_00474368(moby, 1, -1);
            }
            moby_set_eased_height(moby);
        }
        break;
    }
}
