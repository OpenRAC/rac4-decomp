#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x294];
    f32 heightOffset;
    u8 pad298[0x5FC - 0x298];
    f32 height;
    u8 pad600[0xD];
    u8 useJoint;
} Vars;

typedef struct {
    u8 pad00[0x18];
    f32 positionZ;
    u8 pad1C[0xAC - 0x1C];
    Vars *vars;
} Object;

typedef union {
    s32 packed __attribute__((mode(TI)));
    f32 axis[4];
} Position;

extern void moby_joint_world_position_pal(void *, s32, void *);

/* Set the height offset from joint zero or half the configured height. */
void hover_drone_set_height_offset(Object *object)
{
    Vars *vars = object->vars;
    f32 heightOffset;
    f32 operand;

    if (vars->useJoint) {
        Position joint;

        moby_joint_world_position_pal(object, 0, &joint);
        heightOffset = joint.axis[2];
        operand = object->positionZ;
        heightOffset -= operand;
    } else {
        heightOffset = vars->height;
        operand = 0.5f;
        heightOffset *= operand;
    }
    vars->heightOffset = heightOffset;
}
