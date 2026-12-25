/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Angles;

typedef struct {
    u8 pad0[8];
    void *(*f8)(void *, f32 *);
    u8 padC[4];
    Angles (*f10)(void *, f32 *);
    s32 (*f14)(void *);
    Angles (*f18)(void *, f32 *);
} Info;

typedef struct {
    u8 pad0[0x22C];
    f32 f22C;
    f32 f230;
    f32 f234;
    f32 f238;
    u8 pad23C[0x254 - 0x23C];
    void *f254;
    f32 f258;
    f32 f25C;
    f32 f260;
    f32 f264;
} Aim;

typedef struct {
    u8 pad0[0x20];
} Moby;

extern f32 math_atan2(f32, f32);
extern void func_L00_005F1778(void *, vu0_q *, s32);
extern Info *func_L01_004FA638(Moby *);
extern void func_L01_004FBE58(Moby *, Aim *, Angles *, f32 *, f32 *, f32 *, f32 *, s32, f32);
extern vu0_q func_L01_004FD458(Moby *);

/* The length of v seen from above. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Lets the class behind a weapon mount aim it: at the target that the class picks or by its own angles, then its second
   set of angles, which follows the first when the class has none. Returns what the class's fire test says. */
s32 func_L01_004FC070(Moby *self, Aim *aim) {
    Info *info;
    void *target;
    Angles angles;
    f32 scale;
    s32 result = 0;

    if (aim->f254 == NULL) {
        return 0;
    }
    info = func_L01_004FA638(self);
    scale = 1.0f;
    target = NULL;
    if (info->f8 != NULL) {
        target = info->f8(aim->f254, &scale);
    }
    if (target != NULL) {
        vu0_q flat;
        vu0_q way;

        func_L00_005F1778(target, &flat, 0);
        way = func_L01_004FD458(self);
        angles.f[0] = 0.0f;
        way = vu0_sub_xyz(flat, way);
        angles.f[1] = -math_atan2(flat_length(way), vec_z(way));
        angles.f[2] = math_atan2(vec_x(way), vec_y(way));
        func_L01_004FBE58(self, aim, &angles, &aim->f22C, &aim->f234, &aim->f230, &aim->f238, 1, scale);
    } else if (info->f10 != NULL) {
        scale = 1.0f;
        angles.q = info->f10(aim->f254, &scale).q;
        func_L01_004FBE58(self, aim, &angles, &aim->f22C, &aim->f234, &aim->f230, &aim->f238, 1, scale);
    }
    if (info->f18 != NULL) {
        scale = 1.0f;
        angles.q = info->f18(aim->f254, &scale).q;
        func_L01_004FBE58(self, aim, &angles, &aim->f258, &aim->f260, &aim->f25C, &aim->f264, 0, scale);
    } else {
        aim->f258 = aim->f22C;
        aim->f25C = aim->f230;
        aim->f260 = aim->f234;
        aim->f264 = aim->f238;
    }
    if (info->f14 != NULL) {
        result = info->f14(aim->f254);
    }
    return result;
}
