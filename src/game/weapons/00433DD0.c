/* cflags: @divpad -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    char pad[0x1A0];
    u8 *frames;
} Defs;

extern Defs D_00270918;
extern s32 func_00435460(void *, vu0_q *);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Makes one puff whose colour fades from half opaque to clear. */
static __inline__ u8 *puff(vu0_q *position, vu0_q *speed, s32 life, s32 frame, s32 color)
{
    return func_00494FC8(position, speed, life, frame, (color & 0xFFFFFF) | 0x7F000000, color & 0xFFFFFF, 63000.004f, 105000.0f, 0.0f, 0);
}

/* Puts three smoke puffs at random points of the object's list, which is built in the scratchpad. */
void func_00433DD0(void *moby)
{
    vu0_q pos;
    vu0_q velocity;
    s32 color = 0x804020;
    s32 count;
    s32 i;

    count = func_00435460(moby, (vu0_q *)0x70000000);

    for (i = 0; i < 3; i++) {
        u8 *particle;
        s32 life;
        s32 index;
        s32 frame;

        func_00472798(&pos, 0.0f, 0.2f);
        index = rand_below(count);
        pos = vu0_add_xyz(pos, ((vu0_q *)0x70000000)[index]);
        qzero(&velocity);
        life = rand_int(1, 2);
        frame = rand_below(10);
        particle = puff(&pos, &velocity, life, frame, color);
        if (particle != 0) {
            particle[3] = 0x48;
            particle[2] = D_00270918.frames[rand_below(4)];
        }
    }
}
