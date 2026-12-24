/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 pad20[0x30];
    vu0_q f50[3];
    u8 f80[0x20];
    u8 fA0[0x70];
    u8 f110[3][0x80];
    u8 f290[0x80];
    u8 f310[0x80];
    u8 f390[0x80];
    u8 f410[0x80];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 D_0021DDB8;
extern u8 *D_0022121C;

extern void func_0041CD18(Moby *, u8 *, vu0_q, vu0_q, vu0_q, vu0_q);
extern void func_0041CE70(Moby *, u8 *, vu0_q, u8 *, u8 *);
extern void func_0041D270(Moby *, vu0_q, u8 *, u8 *, f32);
extern void func_0041DA98(Moby *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_00472560(s32);
extern void func_00472798(vu0_q *, f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);

static __inline__ vu0_q any_of(const vu0_q *points) {
    return points[func_00472560(3)];
}

static __inline__ void add_to(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ void take_from(vu0_q *v, const vu0_q *by) {
    *v = vu0_sub_xyz(*v, *by);
}

static __inline__ void scale_ptr(vu0_q *v, const vu0_q *by) {
    *v = vu0_scale_xyz(*v, *by);
}

static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    vu0_q result = *a;

    take_from(&result, b);
    return result;
}

/* Keeps three crackling beams running between the tips of a moby and a point, and queues them for drawing. */
void func_0041DC08(Moby *moby, s32 force) {
    Vars *vars = moby->vars;
    vu0_q points[6];
    vu0_q target;
    vu0_q offset;
    s32 i;

    /* Two countdowns that do nothing, one for each half of the points; the disc has them too. */
    {
        s32 left = 2;

        do {
            left--;
        } while (left != -1);
    }
    {
        s32 left = 2;

        do {
            left--;
        } while (left != -1);
    }
    func_0046C978(moby, 0, &target);
    func_0046C978(moby, 2, &points[0]);
    func_0046C978(moby, 3, &points[1]);
    func_0046C978(moby, 4, &points[2]);
    if (force || D_0021DDB8 == D_0021DDB8 / 4 * 4) {
        vu0_q place;
        vu0_q ahead;
        vu0_q closer = vu0_const_x(0x3ECCCCCD);

        func_00472798(&offset, 0.0f, 0.7f);
        place = moby->basis[0];
        ahead = vu0_const_x(0x3F666666);
        scale_ptr(&place, &ahead);
        add_to(&place, &offset);
        vars->f50[2] = place;
        func_00472798(&offset, 0.0f, 0.7f);
        vars->f50[0] = func_004756E0(points[0], points[2], 0.5f);
        place = difference(&vars->f50[0], &points[1]);
        scale_ptr(&place, &closer);
        add_to(&place, &offset);
        vars->f50[0] = place;
        func_00472798(&offset, 0.0f, 0.7f);
        vars->f50[1] = func_004756E0(points[1], points[2], 0.5f);
        place = difference(&vars->f50[1], &points[0]);
        scale_ptr(&place, &closer);
        add_to(&place, &offset);
        vars->f50[1] = place;
    }
    for (i = 0; i < 3; i++) {
        vu0_q middle = points[i];

        add_to(&middle, &vars->f50[i]);
        points[i + 3] = middle;
        func_0041CD18(moby, vars->f110[i], points[i], target, points[i + 3], target);
    }
    func_0041CE70(moby, vars->f290, any_of(points), &vars->f1C, &vars->f1E);
    func_0041CE70(moby, vars->f310, any_of(points), &vars->f1D, &vars->f1F);
    func_0041D270(moby, any_of(points), vars->f80, vars->f390, 0.03f);
    func_0041D270(moby, any_of(points), vars->fA0, vars->f410, 0.07f);
    func_004493E8(&D_0022121C, func_0041DA98, moby);
}
