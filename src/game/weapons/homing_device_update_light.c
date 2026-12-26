/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q size;
    vu0_q position;
} Light;

typedef struct {
    u8 pad0[0x24];
    s32 light;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Light point_lights[];
extern s32 point_light_add(const void *, f32, f32, f32, f32, f32);

/* Gives the object its light, or moves the one it has to where the object is. */
void homing_device_update_light(Moby *moby) {
    Vars *vars = moby->vars;

    if (is_online_game == 0 && D_0021EDD8 == 0 && vars->light == -1) {
        vars->light = point_light_add(&moby->position, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
    } else {
        Light *light = &point_lights[vars->light];

        if (light != 0) {
            light->position = moby->position;
            light->position = vu0_set_w(light->position, vu0_w_const(0x40A0));
            light->size = vu0_pack(vu0_pair_const(0x3E000000, 0x3E800000), vu0_pair_const(0x3F000000, 0));
        }
    }
}
