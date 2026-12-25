/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

extern s32 D_00223220[2];
extern u8 *D_00298A58[];
extern vu0_q func_0047B5F8(vu0_q, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00494C08(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00495728(vu0_q *, vu0_q *, s32, f32);

typedef struct {
    u8 pad[0x10];
    vu0_q position;
} Object;

/* One frame of a blast's smoke: three rising puffs coloured by the level, and a ray in a small random direction. */
void func_L01_00439BD0(Object *blast)
{
    vu0_q position, velocity, start, direction;
    vu0_q ones = vu0_ones();
    s32 level = 0;
    s32 i;

    func_0047B5F8(blast->position, 1);
    for (i = 2; i >= 0; i--) {
        f32 pitch = func_00472EB8(-0.9599311f, -1.3962634f);
        f32 yaw = func_00472F70();
        f32 size;
        vu0_q offset;
        s32 color;
        u8 *particle;

        velocity = func_004FF8C0(D_00223220, func_00472EB8(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        size = func_00472EB8(0.65f, 0.85f) * 210000.0f;
        offset = func_L00_005EEBD0(0.0f, 0.3f);
        position = vu0_add_xyz(blast->position, offset);
        color = 0x28323232;
        if (level >= 2) {
            color = (color & 0xFF000000) | 0x204080;
        }
        particle = func_00494C08(&position, &velocity, color, 0x08101010, size, 0.5f, func_00472E70(12, 21), 1, 1, -1, 1);
        if (particle != 0) {
            particle[2] = D_00298A58[0x5B][1];
            if (level == 2) {
                particle[2] = D_00298A58[0x5B][3];
            }
            if (level == 3) {
                particle[2] = D_00298A58[0x5B][3];
            }
        }
    }
    func_00473078(&start, 0.0f, 0.025f);
    start = vu0_add_xyz(start, blast->position);
    direction = vu0_sub_xyz(blast->position, start);
    direction = vu0_resize_by(&direction, -0.015000001f, ones);
    func_00495728(&start, &direction, 17, 5.0f);
}
