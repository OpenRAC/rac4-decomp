/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 unused[0x170];
    u8 *f170;
} Sheets;
extern Sheets D_00298A58;
extern u8 D_L00_00222390[8];

extern void func_0046D258(u8 *, s32, void *);
extern s32 func_00472E40(s32);
extern f32 func_00472F10(f32, f32);
extern u8 *func_00493A18(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00495728(vu0_q *, vu0_q *, s32, f32);

/* Sparks over the object, or over its owner: a chance of one large flash, two sparks at a jittered point and two
   short streaks aimed back at the middle. */
void func_L01_0042CE60(u8 *moby)
{
    vu0_q offset, position, jitter, origin, delta;
    u8 *particle;
    f32 duration;
    s32 i;
    vu0_q *start;
    s32 j;

    if (*(u8 **)(moby + 0xB8)) {
        func_0046D258(*(u8 **)(moby + 0xB8), 0, moby + 0x10);
    }
    position = *(vu0_q *)(moby + 0x10);
    start = &position;
    duration = 157500.0f;
    if (func_00472E40(2)) {
        particle = func_00493A18(start, D_L00_00222390, 4, 6, 0x409020, (s32)func_00472F10(1.0f, -1.0f),
                                 630000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[2] = D_00298A58.f170[1];
        }
    }
    offset = func_L00_005EEBD0(0.0f, 0.01f);
    jitter = vu0_add_xyz(position, offset);
    for (i = 1; i >= 0; i--) {
        particle = func_00493A18(&jitter, D_L00_00222390, 4, 0x7F, 0x408020, (s32)func_00472F10(1.0f, -1.0f),
                                 duration * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[3] = func_00472E40(2) ? 0x48 : 0x44;
            particle[2] = D_00298A58.f170[0];
        }
    }
    for (j = 1; j >= 0; j--) {
        func_00473078(&origin, 0.025f, 0.15f);
        {
            vu0_q middle = position;
            origin = vu0_add_xyz(origin, middle);
            delta = vu0_sub_xyz(middle, origin);
        }
        delta = vu0_resize_at(&delta, 0.050000004f);
        func_00495728(&origin, &delta, 12, 1.0f);
    }
}
