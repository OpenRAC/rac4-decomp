/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "pal/scene_slot.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q points[0];
} ScenePolygon;

extern char *level_splines[];

/* Clear the slot flags and set each polygon vertex W to -1. */
void camera_scene_reset(s32 index)
{
    SceneSlotState *state = D_L01_00222A90[index].state;
    s32 id = state->polygon;
    s32 i;
    ScenePolygon *polygon;

    state->f105 = 0;
    state->f106 = 0;
    state->fFC = 0;
    state->f100 = 0;
    state->f107 = 0;
    state->f104 = 0;
    if (id == -1)
        return;

    polygon = (ScenePolygon *)level_splines[id];
    for (i = 0; i < polygon->count; i++) {
        polygon->points[i] = vu0_set_w(polygon->points[i], vu0_w_const(0xBF80));
    }
}
