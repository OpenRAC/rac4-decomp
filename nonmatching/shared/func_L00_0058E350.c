/* Not matching yet: BYTES 102/640 (tools/try_func.py func_L00_0058E350 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    u8 pad1[0x470 - 0x30];
} CameraView;

extern CameraView D_0022CAE0[];
extern f32 func_00453958(f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00473B10(f32, f32, f32, f32, f32);

static inline f32 dot_xyz(vu0_q *saved, vu0_q a, vu0_q b)
{
    vu0_q r = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    saved[0] = r;
    return vu0_read_x(r);
}

static inline f32 dot_w(vu0_q *saved, vu0_q a, vu0_q b, vu0_q w)
{
    vu0_q r = vu0_reduce_xyz(vu0_mul(a, b), w);
    saved[0] = r;
    return vu0_read_x(r);
}

#define length_of(sumslot, sum)                                       \
    __extension__({                                                    \
        vu0_q r_, s_ = (sum);                                          \
        __asm__("vsqrt Q, %0x" : : "j"(s_));                           \
        (sumslot) = s_;                                                \
        __asm__("vwaitq" : :);                                         \
        __asm__("vaddq.x %0, $vf0, Q" : "=j"(r_) : "m"(sumslot));      \
        r_;                                                            \
    })

static inline f32 ratio(f32 a, f32 b)
{
    return a / b;
}

/* Steers the camera towards sitting behind a direction and writes a virtual right-stick x. */
f32 func_L00_0058E350(u8 *camera, vu0_q *direction, f32 limit)
{
    vu0_q saved[3];
    vu0_q ones;
    u8 *follow = *(u8 **)(camera + 0x70);
    u8 *stick = follow + 0x1E0;
    CameraView *view = &D_0022CAE0[*(s32 *)(camera + 0x94)];
    f32 turn = 0.0f;
    f32 length;
    f32 angle;
    f32 sign;
    f32 dot;
    vu0_q flat_direction;
    vu0_q flat_arm;
    vu0_q arm;
    vu0_q up;

    flat_direction = *direction;
    up = view->up;
    flat_direction = vu0_sub_xyz(flat_direction, vu0_scale_xyz(up, vu0_float_x(dot_xyz(saved, flat_direction, up))));
    up = vu0_scale_xyz(up, vu0_float_x(dot_xyz(saved, *(vu0_q *)(follow + 0x180), up)));
    flat_arm = *(vu0_q *)(follow + 0x180);
    flat_arm = vu0_sub_xyz(flat_arm, up);
    dot = dot_xyz(saved, flat_direction, flat_arm);
    length = vu0_read_x(saved[2] = length_of(saved[1], vu0_reduce_xyz(vu0_square(flat_direction), vu0_ones())));
    ones = vu0_ones();
    if (length == 0.0f) {
        return 0.0f;
    }
    length *= vu0_read_x(saved[1] = length_of(saved[0], vu0_reduce_xyz(vu0_square(flat_arm), ones)));
    if (length == 0.0f) {
        return turn;
    }
    angle = 1.5707964f - func_00453958(dot / length);
    {
        sign = dot_w(saved, vu0_cross_xyz(flat_direction, view->up, flat_direction), flat_arm, ones);
        if (0.0f <= sign) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
    }
    turn = func_00453B58(3.1415927f, angle);
    if (limit != 0.0f && limit < __builtin_fabsf(turn)) {
        return turn;
    }
    {
        f32 amount = func_00473B10(-1.0f, 0.0f, 1.0f, 0.0f, ratio(turn, 1.5707964f));
        *(f32 *)(stick + 0x1C) = (1.0f < amount ? 1.0f : amount) * sign;
    }
    return turn;
}
