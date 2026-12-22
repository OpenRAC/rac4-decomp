/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 start;
    f32 end;
    f32 spin;
    f32 angle;
    s32 value;
    s32 pad34;
    u32 color;
    s32 life;
    s32 duration;
    void *owner;
    u8 pad48[8];
} Particle;

extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_00472690(void);
extern f32 func_00472630(f32, f32);

extern s32 D_002239D0;
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern u8 *func_00492EC8(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);

typedef struct {
    u8 pad00[0x2CD0];
    vu0_q position;
} Target;

void func_L01_0042A198(const vu0_q *origin, const Target *target)
{
    vu0_q pos, velocity;
    vu0_q delta = vu0_sub_xyz(target->position, *origin);
    f32 heading = func_004539F0(vec_x(delta), vec_y(delta));
    s32 i;

    for (i = 0; i < 15; i++) {
        f32 speed = func_004725D8(0.5f, 1.0f);
        s32 spin = (s32)func_00472630(1.0f, 2.0f);
        f32 pitch, yaw, size;
        vu0_q offset;

        /* Keep both size draws. Only the second size is passed to the emitter. */
        size = func_004725D8(0.05f, 0.2f) * 210000.0f;
        pitch = func_004725D8(0.0f, 1.39626336f);
        yaw = func_00453B10(heading, func_00472630(0.0f, 1.39626336f));
        velocity = func_004FE850(&D_002239D0, speed * 0.016666668f, yaw, pitch);

        offset = func_L00_005EC1D0(0.0f, 0.1f);
        pos = vu0_add_xyz(*origin, offset);
        size = func_004725D8(0.05f, 0.2f) * 210000.0f;
        func_00492EC8(&pos, &velocity, 30, 127, 0x7F7F7F, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
