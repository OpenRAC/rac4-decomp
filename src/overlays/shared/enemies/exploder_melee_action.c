#include "common.h"
#include "names/levels.h"

typedef struct ExploderVars {
    char _p0[0x351];
    u8 attack_damage;
} ExploderVars;

typedef struct ExploderMoby {
    char _p0[0xAC];
    ExploderVars *vars;
} ExploderMoby;

extern f32 func_L00_005DD730(ExploderMoby *arg0);
extern void func_L00_005DE048(void *, s32, void *);
extern void damage_record_init_level(void *arg0, ExploderMoby *arg1, s32 arg2, f32 arg3);
extern void coll_test_sphere(void *arg0, s32 arg1, ExploderMoby *arg2, void *arg3, f32 arg4);

/* Action handler: on update, between animation frames 14 and 16, damages a half unit sphere at
   the first joint. */
s32 exploder_melee_action(ExploderMoby *moby, s32 event) {
    ExploderVars *pvars = moby->vars;
    s32 hit[12];
    s32 joint_position[4];
    f32 frame;

    if (event == 1) {
        frame = func_L00_005DD730(moby);
        if (frame >= 14.0f && frame <= 16.0f) {
            func_L00_005DE048(moby, 0, joint_position);
            damage_record_init_level(hit, moby, 0x801, pvars->attack_damage);
            coll_test_sphere(joint_position, 0, moby, hit, 0.5f);
        }
    }
    return 1;
}
