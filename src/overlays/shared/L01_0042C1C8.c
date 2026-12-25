/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 unused[0x170];
    u8 *f170;
} Sheets;
extern Sheets D_00298958;
extern u8 D_00222B50[8];

extern void moby_joint_world_position(u8 *, s32, void *);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *func_00492EC8(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_00494B40(vu0_q *, vu0_q *, s32, f32);

/* Sparks over the object, or over its owner: a chance of one large flash, two sparks at a jittered point and two
   short streaks aimed back at the middle. */
void func_L01_0042C1C8(u8 *moby)
{
    vu0_q offset, position, jitter, origin, delta;
    u8 *particle;
    f32 duration;
    s32 i;
    vu0_q *start;
    s32 j;

    if (*(u8 **)(moby + 0xB8)) {
        moby_joint_world_position(*(u8 **)(moby + 0xB8), 0, moby + 0x10);
    }
    position = *(vu0_q *)(moby + 0x10);
    start = &position;
    duration = 157500.0f;
    if (rand_below(2)) {
        particle = func_00492EC8(start, D_00222B50, 5, 6, 0x409020, (s32)rand_range_signed(1.0f, -1.0f),
                                 630000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[2] = D_00298958.f170[1];
        }
    }
    offset = func_L00_005EC1D0(0.0f, 0.01f);
    jitter = vu0_add_xyz(position, offset);
    for (i = 1; i >= 0; i--) {
        particle = func_00492EC8(&jitter, D_00222B50, 5, 0x7F, 0x408020, (s32)rand_range_signed(1.0f, -1.0f),
                                 duration * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = D_00298958.f170[0];
        }
    }
    for (j = 1; j >= 0; j--) {
        func_00472798(&origin, 0.025f, 0.15f);
        {
            vu0_q middle = position;
            origin = vu0_add_xyz(origin, middle);
            delta = vu0_sub_xyz(middle, origin);
        }
        delta = vu0_resize_at(&delta, 0.041666668f);
        func_00494B40(&origin, &delta, 15, 1.0f);
    }
}
