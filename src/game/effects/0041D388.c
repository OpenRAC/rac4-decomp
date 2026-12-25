#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/game.h"

typedef struct Entity Entity;
typedef struct Vars Vars;
struct Entity {
    u8 unknown0[0x10];
    vu0_q position;
    u8 unknown20[3];
    u8 mode;
    u8 unknown24[0x88];
    Vars *vars;
    u8 unknownB0[0xC];
    s16 classId;
};
struct Vars {
    Entity *target;
    u8 unknown4[0x18];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 unknown20[0x60];
    u8 f80[0x20];
    u8 fA0[0x70];
    u8 f110[0x80];
    u8 f190[0x80];
    u8 f210[0x80];
    u8 f290[0x80];
    u8 f310[0x80];
    u8 f390[0x80];
    u8 f410[0x80];
};

extern PalObjectCallbackNode *D_0022121C;
extern void moby_joint_world_position(void *object, s32 bone, void *out);
extern void beam_set_segments(Entity *entity, void *out, vu0_q a, vu0_q b, vu0_q c, vu0_q d);
extern void func_0041CE70(Entity *entity, void *out, vu0_q a, u8 *b, u8 *c);
extern void func_0041D270(Entity *entity, vu0_q a, void *b, void *c, f32 d);
extern void func_0041DA98(Entity *entity);

/* For a class 0x1099 target: when mode >= 0x40, rebuilds seven blocks from both objects' bones, then queues func_0041DA98. */
void func_0041D388(Entity *entity)
{
    Vars *vars = entity->vars;
    vu0_q base;
    vu0_q bone;
    vu0_q targetBone;

    if (!vars->target || vars->target->classId != 0x1099) {
        return;
    }
    if (entity->mode >= 0x40) {
        moby_joint_world_position(entity, 0, &base);
        moby_joint_world_position(entity, 2, &bone);
        moby_joint_world_position(vars->target, 0, &targetBone);
        beam_set_segments(entity, vars->f110, bone, base, targetBone, vars->target->position);
        moby_joint_world_position(entity, 3, &bone);
        moby_joint_world_position(vars->target, 1, &targetBone);
        beam_set_segments(entity, vars->f190, bone, base, targetBone, vars->target->position);
        moby_joint_world_position(entity, 4, &bone);
        moby_joint_world_position(vars->target, 2, &targetBone);
        beam_set_segments(entity, vars->f210, bone, base, targetBone, vars->target->position);
        func_0041CE70(entity, vars->f290, vars->target->position, &vars->f1C, &vars->f1E);
        func_0041CE70(entity, vars->f310, vars->target->position, &vars->f1D, &vars->f1F);
        func_0041D270(entity, vars->target->position, vars->f80, vars->f390, 0.03f);
        func_0041D270(entity, vars->target->position, vars->fA0, vars->f410, 0.07f);
    }
    callback_list_append(&D_0022121C, (PalObjectCallback)func_0041DA98, entity);
}
