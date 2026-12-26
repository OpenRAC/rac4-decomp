/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct {
    u8 pad00[0x14];
    s16 f14;
} SceneSlotBinding;

typedef struct {
    u8 pad00[0x40];
    SceneSlotBinding binding;
} SceneSlotObjectData;

typedef struct {
    u8 pad00[0x70];
    SceneSlotObjectData *data;
    u8 pad74[0x12];
    s16 mode;
} SceneSlotObject;

typedef struct {
    u8 pad00[0x50];
    SceneSlotObject *actor;
} SceneSlotPlayer;

typedef struct {
    u8 pad00[4];
    SceneSlotObject *object;
    u8 pad08[0x18];
    s32 polygon;
    u8 pad24[0x8E];
    u8 fB2;
    u8 fB3;
    u8 fB4;
    u8 padB5[0x47];
    s32 fFC;
    s32 f100;
    u8 f104;
    u8 f105;
    u8 f106;
    u8 f107;
    s32 f108;
} SceneSlotState;

typedef struct {
    u8 pad00[0x1C];
    SceneSlotState *state;
} SceneSlot;

extern SceneSlot *level_camera_records_l01;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q points[0];
} ScenePolygon;

extern char *level_splines[];

/* Clear the slot flags and set each polygon vertex W to -1. */
void camera_scene_reset(s32 index)
{
    SceneSlotState *state = level_camera_records_l01[index].state;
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
