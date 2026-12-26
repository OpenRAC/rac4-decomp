/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q up;
} Body;

typedef struct {
    u8 pad0[0x5C0];
    vu0_q offset;
    u8 pad5D0[0x2090];
    u8 x2660;
    u8 pad2661[0x88F];
    Body *body;
} Player;

typedef struct {
    u8 pad0[0x88];
    Player *player;
    u8 pad8C[0xC];
    s16 light;
    s16 timer;
} Vars;

typedef struct {
    u8 pad0[0x54];
    u8 state;
    u8 pad55[0x57];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q axis;
} Moby;

typedef struct {
    vu0_q color;
    vu0_q position;
} Light;

extern Light point_lights[];

extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern s32 point_light_add(const void *, f32, f32, f32, f32, f32);
extern void point_light_remove(s32);
extern s32 timer_tick_short(s16 *);

/* Moves the light of a flash that fades in over ten frames and out over the rest. */
void multi_launcher_update_flare_light(Moby *moby) {
    vu0_q position;
    vu0_q offset;
    Vars *vars = moby->vars;

    if (!vars->player) {
        return;
    }
    if (moby->state != 2 && vars->timer > 0) {
        f32 green, blue, red;

        if (vars->timer >= 11) {
            f32 t = 12 - vars->timer;

            red = t * 0.5f;
            green = t * 0.8f * 0.5f;
            blue = t * 0.5f * 0.5f;
        } else {
            f32 t = vars->timer;

            red = t * 0.1f;
            green = t * 0.8f * 0.1f;
            blue = t * 0.5f * 0.1f;
        }
        if (vars->player->x2660) {
            offset = moby->axis;
            offset = vu0_scale_xyz(offset, vu0_const_x(0xBF800000));
            moby_joint_world_position_pal(moby, 0, &position);
        } else {
            offset = vars->player->offset;
            moby_joint_world_position_pal(moby, 0, &position);
        }
        position = vu0_add_xyz(position, offset);
        position = vu0_add_xyz(position, vu0_scale_xyz(vars->player->body->up, vu0_const_x(0x3E99999A)));
        if (vars->light == -1) {
            vars->light = point_light_add(&position, 8.0f, 0.0f, red, green, blue);
        } else {
            Light *light = &point_lights[vars->light];

            light->position = position;
            light->position = vu0_set_w(light->position, vu0_w_const(0x4100));
            light->color = vu0_set_xyz(light->color, vu0_join(vu0_quad_floats(red, green), vu0_z_and_zero(blue)));
        }
        timer_tick_short(&vars->timer);
    } else if (vars->light != -1) {
        point_light_remove(vars->light);
        vars->light = -1;
        vars->timer = 0;
    }
    if (moby->state == 2) {
        if (vars->light != -1) {
            point_light_remove(vars->light);
        }
        vars->light = -1;
        vars->timer = 0;
    }
}
