/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q offset;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x4F];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern s32 D_002225A0;
extern s32 zero_vector[2];
extern f32 D_0022260C;
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 moby_debris_update(Moby *);
extern void moby_delete(void *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_class_on_moby(s32, s32, void *, s32);
extern void effect_spawn_impact_burst(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);
extern vu0_q moby_local_to_world(void *, vu0_q, f32, f32, f32);
extern void lightning_bolt_draw(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, f32, s32, s32);

/* The point at the offset an object keeps in its own axes. */
static __inline__ vu0_q offset_point(Moby *moby, vu0_q offset) {
    return moby_local_to_world(moby, moby->position, vec_x(offset), vec_y(offset), vec_z(offset));
}

/* A part that hums, throws sparks from one of its points, and blows up when it is hit or by chance. */
void humming_debris_part_update(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        sound_play_class_on_moby(0, 4, moby, 0x267E);
        moby_set_state(moby, 1, -1);
    case 1:
        if (moby_debris_update(moby) || (D_0022260C > 0.9f && rand_below(10) == 0)) {
            vu0_q point = offset_point(moby, vars->offset);

            explosion_spawn(point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)rand_range(2.0f, 5.0f), moby->scale * 9.0f,
                          0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
            moby_set_state(moby, 2, -1);
        } else if (rand_below(6) == 0) {
            vu0_q point = offset_point(moby, vars->offset);
            f32 x = rand_range(-1.05f, 1.05f);
            f32 y = rand_range(-0.9f, 0.9f);
            f32 z = rand_range(-0.9f, 0.9f);
            vu0_q way = vu0_scale_xyz(vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z)), vu0_load_x(moby->scale));

            point = vu0_add_xyz(point, way);
            vu0_normalize(&way);
            effect_spawn_impact_burst(&D_002225A0, point, way, 5.0f, 0x7F808080, 0x808080, 1, 1);
            lightning_bolt_draw(moby, point, way, 30.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.5f, 0, 0);
        }
        break;
    case 2:
        sound_stop_by_index(0, moby);
        sound_play_class_on_moby(1, 0, moby, 0x267E);
        moby_delete(moby);
        break;
    }
}
