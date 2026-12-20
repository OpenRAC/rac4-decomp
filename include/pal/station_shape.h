#ifndef PAL_STATION_SHAPE_H
#define PAL_STATION_SHAPE_H

#include "vu0.h"

typedef union {
    vu0_q packed;
    f32 lane[4];
} StationShapePosition;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
} StationShapeVars;

typedef struct {
    u8 pad00[0x10];
    StationShapePosition position;
    u8 pad20[0xAC - 0x20];
    StationShapeVars *vars;
} StationShapeObject;

typedef struct {
    u8 data[0x20];
} StationDef20;

typedef struct Vec3Obj Vec3Obj;

extern u8 D_24B080[];
extern StationDef20 D_0024B0A0;
extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 func_L01_00572B30(u8 *record, u8 *test, f32 z, s32 value);

/* Set the flag and test the position against shape 5 using the reloaded Z coordinate. */
static inline void updateStationShape(void *data, s32 mode)
{
    StationShapeObject *object = data;
    StationShapeVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    func_L01_00573B80((Vec3Obj *)D_24B080, vec_x(position), vec_y(position), 2.5f);
    do {
        func_L01_00572B30(D_24B080, D_0024B0A0.data, object->position.lane[2], mode);
    } while (0);
}

#endif
