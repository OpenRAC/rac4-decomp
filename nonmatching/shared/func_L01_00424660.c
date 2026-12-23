/* Not matching yet: BYTES 8/584 (4 words differ) (tools/try_func.py func_L01_00424660 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q position;
    u8 pad30[0x10];
    vu0_q end;
    f32 angle[3];
    f32 rate[3];
    f32 radius[3];
    f32 angle2[3];
    f32 rate2[3];
    f32 radius2[3];
    s32 release;
    void *owner;
    s32 life;
    s32 age;
    s32 done;
    u8 padAC[4];
} Type1;

s32 D_00221184 = 0;
extern Type1 D_00396410[];
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern vu0_q func_00477B90(f32);

/* Starts a comet effect from the owner to end in the first free entry: a jittered start, two sets of random angles,
 * speeds and radii, and its life. */
void func_L01_00424660(u8 *owner, vu0_q *end, s32 life) {
    s32 i;
    Type1 *p;
    vu0_q jitter;

    for (i = 0; i < D_00221184; ++i) {
        p = &D_00396410[i];
        if (p->owner == 0) {
            p->owner = owner;
            p->position = *(vu0_q *)(owner + 0x10);
            p->end = *end;
            jitter = func_00477B90(0.1f);
            p->position = vu0_add_xyz(p->position, jitter);
            p->angle[0] = func_004725D8(-3.1415927f, 3.1415927f);
            p->angle[1] = func_004725D8(-3.1415927f, 3.1415927f);
            p->angle[2] = func_004725D8(-3.1415927f, 3.1415927f);
            p->angle2[0] = func_004725D8(-3.1415927f, 3.1415927f);
            p->angle2[1] = func_004725D8(-3.1415927f, 3.1415927f);
            p->angle2[2] = func_004725D8(-3.1415927f, 3.1415927f);
            p->rate[0] = func_00472630(0.001f, 0.005f);
            p->rate[1] = func_00472630(0.001f, 0.005f);
            p->rate[2] = func_00472630(0.001f, 0.005f);
            p->rate2[0] = func_00472630(0.001f, 0.005f);
            p->rate2[1] = func_00472630(0.001f, 0.005f);
            p->rate2[2] = func_00472630(0.001f, 0.005f);
            p->radius[0] = func_004725D8(3.25f, 4.75f);
            p->radius[1] = func_004725D8(3.25f, 4.75f);
            p->radius[2] = func_004725D8(3.25f, 4.75f);
            p->radius2[0] = func_004725D8(3.25f, 4.75f);
            p->radius2[1] = func_004725D8(3.25f, 4.75f);
            p->radius2[2] = func_004725D8(3.25f, 4.75f);
            p->done = 0;
            qzero(p);
            p->life = life;
            qzero((u8 *)p + 0x10);
            p->age = life;
            p->release = 20;
            break;
        }
    }
}
