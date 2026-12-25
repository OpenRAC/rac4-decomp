#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    char _p0[0x351];
    u8 f351;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

extern f32 func_L00_005DD730(Type1 *arg0);
extern void func_L00_005DE048(void *, s32, void *);
extern void func_L01_00592CD0(void *arg0, Type1 *arg1, s32 arg2, f32 arg3);
extern void coll_test_sphere(void *arg0, s32 arg1, Type1 *arg2, void *arg3, f32 arg4);

/* Action handler: on update, between animation frames 14 and 16, damages a half unit sphere at
   the first joint. */
s32 func_L01_004C3BC0(Type1 *moby, s32 event) {
    Type2 *pvars = moby->fAC;
    s32 hit[12];
    s32 joint_position[4];
    f32 frame;

    if (event == 1) {
        frame = func_L00_005DD730(moby);
        if (frame >= 14.0f && frame <= 16.0f) {
            func_L00_005DE048(moby, 0, joint_position);
            func_L01_00592CD0(hit, moby, 0x801, pvars->f351);
            coll_test_sphere(joint_position, 0, moby, hit, 0.5f);
        }
    }
    return 1;
}
