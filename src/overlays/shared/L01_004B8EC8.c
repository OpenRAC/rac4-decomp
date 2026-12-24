#include "common.h"
#include "vu0.h"
typedef union {
    vu0_q packed;
    f32 lane[4];
} Position;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
    u8 pad483[0x5FC - 0x483];
    f32 f5FC;
} StationVars;

typedef struct {
    u8 pad00[0x10];
    Position position;
    u8 pad20[0xAC - 0x20];
    StationVars *vars;
} StationObject;

typedef struct Vec3Obj Vec3Obj;

extern u8 D_0024B080[];
extern u8 D_L01_0024AFA0[];
extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 func_L01_00572B30(u8 *record, u8 *test, f32 z, s32 value);

/* Mark the vars and update the shape at this station position. */
void func_L01_004B8EC8(void *data, s32 value)
{
    StationObject *object = data;
    StationVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    func_L01_00573B80((Vec3Obj *)D_0024B080, vec_x(position), vec_y(position), 2.5f * vars->f5FC);
    func_L01_00572B30(D_0024B080, D_L01_0024AFA0, vu0_lane_z(*(const vu0_q *)&object->position), value);
}
