#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"

typedef struct Entity Entity;
typedef struct MineLauncherBeamVars MineLauncherBeamVars;
struct Entity {
    u8 unknown0[0x10];
    vu0_q position;
    u8 unknown20[3];
    u8 mode;
    u8 unknown24[0x88];
    MineLauncherBeamVars *vars;
    u8 unknownB0[0xC];
    s16 classId;
};
struct MineLauncherBeamVars {
    Entity *target;
    u8 unknown4[0x18];
    u8 first_arc_frames;
    u8 second_arc_frames;
    u8 first_arc_timer;
    u8 second_arc_timer;
    u8 unknown20[0x60];
    u8 first_swing[0x20];
    u8 second_swing[0x70];
    u8 first_link_beam[0x80];
    u8 second_link_beam[0x80];
    u8 third_link_beam[0x80];
    u8 first_stray_beam[0x80];
    u8 second_stray_beam[0x80];
    u8 first_swing_pose[0x80];
    u8 second_swing_pose[0x80];
};

extern PalObjectCallbackNode *D_0022131C__pal;
extern void moby_joint_world_position_pal(void *object, s32 bone, void *out);
extern void beam_set_segments(Entity *entity, void *out, vu0_q a, vu0_q b, vu0_q c, vu0_q d);
extern void beam_start_stray_arc(Entity *entity, void *out, vu0_q a, u8 *b, u8 *c);
extern void beam_swing_update(Entity *entity, vu0_q a, void *b, void *c, f32 d);
extern void mine_launcher_draw(Entity *entity);

/* For a class 0x1099 target: when mode >= 0x40, rebuilds seven blocks from both objects' bones, then queues `mine_launcher_draw`. */
void mine_launcher_update_held_beams(Entity *entity)
{
    MineLauncherBeamVars *vars = entity->vars;
    vu0_q base;
    vu0_q bone;
    vu0_q targetBone;

    if (!vars->target || vars->target->classId != 0x1099) {
        return;
    }
    if (entity->mode >= 0x40) {
        moby_joint_world_position_pal(entity, 0, &base);
        moby_joint_world_position_pal(entity, 2, &bone);
        moby_joint_world_position_pal(vars->target, 0, &targetBone);
        beam_set_segments(entity, vars->first_link_beam, bone, base, targetBone, vars->target->position);
        moby_joint_world_position_pal(entity, 3, &bone);
        moby_joint_world_position_pal(vars->target, 1, &targetBone);
        beam_set_segments(entity, vars->second_link_beam, bone, base, targetBone, vars->target->position);
        moby_joint_world_position_pal(entity, 4, &bone);
        moby_joint_world_position_pal(vars->target, 2, &targetBone);
        beam_set_segments(entity, vars->third_link_beam, bone, base, targetBone, vars->target->position);
        beam_start_stray_arc(entity, vars->first_stray_beam, vars->target->position, &vars->first_arc_frames, &vars->first_arc_timer);
        beam_start_stray_arc(entity, vars->second_stray_beam, vars->target->position, &vars->second_arc_frames, &vars->second_arc_timer);
        beam_swing_update(entity, vars->target->position, vars->first_swing, vars->first_swing_pose, 0.03f);
        beam_swing_update(entity, vars->target->position, vars->second_swing, vars->second_swing_pose, 0.07f);
    }
    callback_list_append(&D_0022131C__pal, (PalObjectCallback)mine_launcher_draw, entity);
}
