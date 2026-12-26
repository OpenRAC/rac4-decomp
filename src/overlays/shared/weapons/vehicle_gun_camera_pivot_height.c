#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x17C];
    f32 baseHeight;
    u8 pad180[0x1E4 - 0x180];
    f32 heightScale;
    u8 pad1E8[0x1FC - 0x1E8];
    f32 displacement;
} HeightVars;

typedef struct {
    u8 pad00[0xAC];
    HeightVars *vars;
} HeightObject;

/* The caller uses the result as Z. The weight can go below zero. */
f32 vehicle_gun_camera_pivot_height(HeightObject *object)
{
    HeightVars *vars = object->vars;

    return vars->baseHeight + vars->heightScale * (1.0f - fabs_asm(vars->displacement));
}
