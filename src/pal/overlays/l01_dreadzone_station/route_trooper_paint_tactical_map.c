#include "pal/deferred_callback_queue.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q packed;
    f32 lane[4];
} Position;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
} StationVars;

typedef struct {
    u8 pad00[0x10];
    Position position;
    u8 pad20[0xAC - 0x20];
    StationVars *vars;
} StationObject;

typedef struct Vec3Obj Vec3Obj;

extern u8 tactical_paint_shape_short[];
extern u8 D_L01_0024B0A0[];
extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 func_L01_00572B30(u8 *record, u8 *test, f32 z, s32 value);

/* Draw-queue callback of a trooper: sets the byte at pvars +0x482 and paints a circle of radius
   2.5 around the moby onto the tactical map; returns the paint result. */
void route_trooper_paint_tactical_map(void *data, s32 value)
{
    StationObject *object = data;
    StationVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    func_L01_00573B80((Vec3Obj *)tactical_paint_shape_short, vec_x(position), vec_y(position), 2.5f);
    do {
        func_L01_00572B30(tactical_paint_shape_short, D_L01_0024B0A0, object->position.lane[2], value);
    } while (0);
}
