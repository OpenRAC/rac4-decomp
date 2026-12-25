/* Not matching yet: SIZE ours 1100 / disc 1108 (tools/try_func.py func_L01_00502B80 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mno-split-addresses -fno-gcse -mvu0-use-vf0-vf8 @divpad */
#include "common.h"

#include "vu0.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0xD40];
    f32 twist;
    f32 size;
    f32 speed;
    f32 width;
    vu0_q end;
    vu0_q drawn;
    u8 pad1[8];
    Target *target;
} BeamState;

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern void func_00472798(vu0_q *, f32, f32);
extern void func_00452E98(vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_00477F80(vu0_q, vu0_q, s32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L01_0055C950(vu0_q, vu0_q, s32, s32, u32, u32, u32, u32, f32, f32, f32);

extern s32 D_0021DDB8[];
extern CollContext D_00242340;
extern vu0_q D_00242360;
s32 D_002226F8 = 0;

static __inline__ s32 check(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ void put(vu0_q *out, vu0_q value)
{
    *out = value;
}

static __inline__ void read(vu0_q *out, const u8 *at)
{
    *out = *(const vu0_q *)at;
}

/* Draws a jittering beam from a moby toward its target and stops it at the first thing it hits. */
void func_L01_00502B80(u8 *moby)
{
    vu0_q pos;
    vu0_q offset;
    vu0_q point;
    vu0_q step;
    vu0_q wanted;
    vu0_q end;
    BeamState *data = *(BeamState **)(moby + 0xAC);
    s32 hit;

    read(&pos, moby + 0x10);
    func_00472798(&offset, 0.25f, 0.45f);
    put(&point, vu0_add_xyz(offset, pos));
    func_00452E98(&pos, 0x31, 0x60804020, 1, data->size * 2.0f, 0.08f, func_00472690());
    func_00452E98(&pos, 0x31, 0x80808080, 1, data->size * 1.5f, 0.08f, func_00472690());
    func_00472798(&offset, 0.25f, 0.45f);
    put(&point, vu0_add_xyz(offset, pos));
    func_00452E98(&point, 0x31, 0x60804020, 1, data->size * 2.0f, 0.08f, func_00472690());
    func_00452E98(&point, 0x31, 0x80808080, 1, data->size * 1.5f, 0.08f, func_00472690());
    func_00472798(&offset, 0.25f, 0.45f);
    put(&point, vu0_add_xyz(offset, pos));
    func_00452E98(&point, 0x31, 0x60804020, 1, data->size * 2.0f, 0.08f, func_00472690());
    func_00452E98(&point, 0x31, 0x80808080, 1, data->size * 1.5f, 0.08f, func_00472690());
    step = vu0_sub_xyz(data->end, pos);
    wanted = vu0_sub_xyz(data->target->position, pos);
    if (D_0021DDB8[0] != D_002226F8) {
        step = func_00477F80(step, wanted, 0, 0.06f);
    }
    D_002226F8 = D_0021DDB8[0];
    step = vu0_resize_at(&step, data->speed * 60.0f);
    step = vu0_add_xyz(step, pos);
    func_004EE000(-1);
    hit = func_00441088(&pos, &step, 2, moby, 0);
    if (hit) {
        if (check(&D_00242340)) {
            u8 *other = D_00242340.entry;
            if ((u8)(other[0x20] ^ 3) == 0) {
                func_00473A88(other, 4, -1);
            }
        }
    }
    func_004EE150();
    if (hit) {
        end = D_00242360;
    } else {
        end = step;
    }
    data->end = end;
    func_L01_0055C950(pos, end, 0xE, 1, 0x4F208020, 0x4F208020, 0x4F208020, 0x4F208020, data->width, 1.0f, data->twist);
    func_L01_0055C950(pos, end, 0xE, 1, 0x7F7F7F10, 0x7F7F7F10, 0x7F7F7F10, 0x7F7F7F10, data->width * 0.5f, 1.0f, -data->twist);
    data->drawn = end;
}
