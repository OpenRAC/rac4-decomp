/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[4];
    vu0_q position;
} Object;

typedef struct {
    u8 frames;
    s32 kind;
    Object *object;
} Vars;

typedef struct {
    s32 f0;
    u32 color;
    u8 frame;
    u8 f9;
    s16 life;
    s32 fC;
    vu0_q position;
    Vars vars;
} Particle;

extern vu0_q camera_position_l00_menu;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Particle update: keeps it on its object, a little towards the camera, or fades it out over its life. */
void particle_update_stick_to_object(Particle *particle) {
    Vars *vars = &particle->vars;
    vu0_q step;

    particle->frame += vars->frames;
    if (vars->kind == 0) {
        particle->position = vars->object->position;
        step = vu0_sub_xyz(camera_position_l00_menu, particle->position);
        step = vu0_resize_at(&step, 0.01f);
        particle->position = vu0_add_xyz(particle->position, step);
    } else if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    } else {
        particle->color = ((s32)(particle->life * 21.1666660f) << 24) | 0xFFFFFF;
    }
}
