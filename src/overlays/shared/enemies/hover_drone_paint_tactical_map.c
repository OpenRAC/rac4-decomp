#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef union {
    vu0_q packed;
    f32 lane[4];
} Position;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
    u8 pad483[0x5FC - 0x483];
    f32 size_scale;
} StationVars;

typedef struct {
    u8 pad00[0x10];
    Position position;
    u8 pad20[0xAC - 0x20];
    StationVars *vars;
} StationObject;

typedef struct Vec3Obj Vec3Obj;

extern u8 tactical_paint_shape[];
extern u8 D_L01_0024AFA0[];
extern s32 tactical_shape_set_circle(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 tactical_map_paint(u8 *record, u8 *test, f32 z, s32 value);

/* Mark the vars and update the shape at this station position. */
void hover_drone_paint_tactical_map(void *data, s32 value)
{
    StationObject *object = data;
    StationVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    tactical_shape_set_circle((Vec3Obj *)tactical_paint_shape, vec_x(position), vec_y(position), 2.5f * vars->size_scale);
    tactical_map_paint(tactical_paint_shape, D_L01_0024AFA0, vu0_lane_z(*(const vu0_q *)&object->position), value);
}
